
#ifndef HUFFMAN_H
#define HUFFMAN_H

typedef struct node {
    long frequency;
    int index;
    char symbol;
    struct node *left;
    struct node *right;
} Node;

typedef struct {
    char symbol;
    long frequency;
    int index;
    char *code;
} Entry;

typedef struct {
    Entry *entries;
    int size;
    Node *root;
} Huffman;

Huffman *create(void);
void add(Huffman *h, char symbol, long frequency);
void calc(Huffman *h);
void print(Huffman *h);
void encode(Huffman *h, char *str);
void decode(Huffman *h, char *bits);
void clear(Huffman *h);
void destroy(Huffman *h);

#endif
