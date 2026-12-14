#include "huffman.h"

Node* create_node(unsigned char symbol, int freq) {                         
    Node *node = (Node*)malloc(sizeof(Node));
    node->symbol = symbol;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

Node* build_huffman_tree(const int *freqs) {                                  //строит так называемое дерево
    Node *nodes[MAX_SYMBOLS];
    int node_count = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {                                   //концы ветвей для символов
        if (freqs[i] > 0) {
            nodes[node_count++] = create_node((unsigned char)i, freqs[i]);
        }
    }

    if (node_count == 0) return NULL;                                         //если ввод пустой
    if (node_count == 1) return nodes[0];

    while (node_count > 1) {
        int min1 = -1, min2 = -1;                                             //поиск двух минимальных
        for (int i = 0; i < node_count; i++) {
            if (min1 == -1 || nodes[i]->freq < nodes[min1]->freq) {
                min2 = min1;
                min1 = i;
            } else if (min2 == -1 || nodes[i]->freq < nodes[min2]->freq) {
                min2 = i;
            }
        }
        Node *parent = create_node(0, nodes[min1]->freq + nodes[min2]->freq);
        parent->left = nodes[min1];
        parent->right = nodes[min2];
        nodes[min1] = parent;
        nodes[min2] = nodes[node_count - 1];
        node_count--;
    }
    return nodes[0];
}

void generate_codes(Node *root, char *current_code, int depth, HuffmanCode *codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        current_code[depth] = '\0';
        strcpy(codes[root->symbol].code, current_code);
        codes[root->symbol].length = depth;
        return;
    }
    if (root->left) {
        current_code[depth] = '0';
        generate_codes(root->left, current_code, depth + 1, codes);
    }
    if (root->right) {
        current_code[depth] = '1';
        generate_codes(root->right, current_code, depth + 1, codes);
    }
}

void free_tree(Node *root) {
    if (root) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}
void print_codes_table(const int *freqs, const HuffmanCode *codes) {
    printf("\nsymbol\tfreq\tcode\n");
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freqs[i] > 0) {
            if (i == ' ') printf("' '\t");
            else printf("'%c'\t", i);
            printf("%d\t%s\n", freqs[i], codes[i].code);
        }
    }
}