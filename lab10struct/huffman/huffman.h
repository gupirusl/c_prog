#ifndef HUFFMAN_H
#define HUFFMAN_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SYMBOLS 256
#define MAX_CODE_LEN 32

typedef struct Node {
    unsigned char symbol;
    int freq;
    struct Node *left, *right;
} Node;

typedef struct {
    char code[MAX_CODE_LEN];
    int length;
} HuffmanCode;

void count_frequencies(const char *text, int *freqs); // module1
void print_frequency_table(const int *freqs);

Node* build_huffman_tree(const int *freqs); //module2
void generate_codes(Node *root, char *current_code, int depth, HuffmanCode *codes);
void free_tree(Node *root);
int get_tree_height(Node *root);

char* encode_text(const char *text, const HuffmanCode *codes, int *out_len); //module3
char* decode_text(const char *encoded_data, int encoded_len, Node *root, int expected_len);

void print_menu(); //module4

#endif