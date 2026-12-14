#include "huffman.h"

void count_frequencies(const char *text, int *freqs) {   //считает частоту встречающихся символов
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        freqs[i] = 0;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        freqs[(unsigned char)text[i]]++;
    }
}

void print_frequency_table(const int *freqs) {           //вывод таблицу
    printf("\nsymbol\tfreq\tcode\n");
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freqs[i] > 0) {
            if (i == ' ') printf("' '\t");
            else if (i == '\n') printf("'\\n'\t");
            else printf("'%c'\t", i);
            printf("%d\n", freqs[i]);
        }
    }
}