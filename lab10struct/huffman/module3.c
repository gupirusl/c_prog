#include "huffman.h"

char* encode_text(const char *text, const HuffmanCode *codes, int *out_len) {            //кодирование текста
    int max_possible_len = strlen(text) * 8 + 1; 
    char *encoded = (char*)malloc(max_possible_len);
    encoded[0] = '\0';
    
    int pos = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char sym = (unsigned char)text[i];
        strcpy(encoded + pos, codes[sym].code);
        pos += codes[sym].length;
    }
    encoded[pos] = '\0';
    *out_len = pos;
    return encoded;
}

char* decode_text(const char *encoded_data, int encoded_len, Node *root, int expected_len) {       //декодирование текста
    if (!root) return NULL;
    char *decoded = (char*)malloc(expected_len + 1);
    int dec_idx = 0;
    Node *current = root;
    for (int i = 0; i < encoded_len; i++) {
        if (encoded_data[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        if (!current->left && !current->right) {
            decoded[dec_idx++] = current->symbol;
            current = root; 
        }
    }
    decoded[dec_idx] = '\0';
    return decoded;
}

void save_packed_file(const char *filename, const char *bit_string, int bit_len, const HuffmanCode *codes, const int *freqs) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        printf("file opening error %s\n", filename);
        return;
    }
    fwrite(bit_string, 1, bit_len, f);
    fclose(f);
}