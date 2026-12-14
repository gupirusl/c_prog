#include "huffman.h"

void print_codes_table(const int *freqs, const HuffmanCode *codes);
void print_menu() {
    printf("\nmenu\n");
    printf("1. input and compress\n");
    printf("2. exit\n");
    printf("input line: ");
}
int main() {
    int choice;
    char *text = NULL;
    long file_size = 0;
    int freqs[MAX_SYMBOLS];
    HuffmanCode codes[MAX_SYMBOLS];
    Node *root = NULL;
    char *encoded = NULL;
    int encoded_len = 0;
    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) break;
        getchar();
        if (choice == 1) {
            printf("enter text to be compressed:\n");
            size_t bufsize = 1024;
            text = (char*)malloc(bufsize);
            size_t len = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                if (len >= bufsize - 1) {
                    bufsize *= 2;
                    text = (char*)realloc(text, bufsize);
                }
                text[len++] = (char)c;
            }
            text[len] = '\0';
            
            if (len == 0) {
                printf("empty input\n");
                free(text);
                continue;
            }

            count_frequencies(text, freqs);

            root = build_huffman_tree(freqs);
            char current_code[MAX_CODE_LEN];
            for (int i = 0; i < MAX_SYMBOLS; i++) {
                codes[i].code[0] = '\0';
                codes[i].length = 0;
            }
            generate_codes(root, current_code, 0, codes);

            printf("\ntext: %zu bytes\n", len);
            print_codes_table(freqs, codes);

            encoded = encode_text(text, codes, &encoded_len);
            
            int compressed_size = (encoded_len + 7) / 8;
            int original_size = (int)len;
            int percent = (int)((compressed_size * 100.0) / original_size);
            
            printf("compressed size: %d bytes, it's %d procents\n", compressed_size, percent);

            char *decoded = decode_text(encoded, encoded_len, root, original_size);
            
            if (decoded && strcmp(text, decoded) == 0) {
                printf("check: unboxing matched\n");
            } else {
                printf("check: unboxing error\n");
            }

            FILE *f = fopen("packed.txt", "w");
            if (f) {
                fputs(encoded, f);
                fclose(f);
                printf("result saved in packed.txt (in binary)\n");
            }

            free(text);
            free(encoded);
            free(decoded);
            free_tree(root);
            root = NULL;
            
        } else if (choice == 2) {
            break;
        }
    }
    return 0;
}