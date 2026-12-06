#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

void free_tree(Node *node) {
    if (node == NULL)return;

    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

void invalidate(Huffman *h) {
    free_tree(h->root);
    h->root = NULL;

    for (int i = 0; i < h->size; i++) {
        free(h->entries[i].code);
        h->entries[i].code = NULL;
    }
}

Huffman *create(void) {
    Huffman *h = malloc(sizeof(Huffman));

    if (h == NULL)return NULL;

    h->entries = NULL;
    h->size = 0;
    h->root = NULL;
    return h;
}

void add(Huffman *h, char symbol, long frequency) {
    if (frequency <= 0)return;

    for (int i = 0; i < h->size; i++) {
        if (h->entries[i].symbol == symbol) {
            invalidate(h);
            h->entries[i].frequency = frequency;
            return;
        }
    }

    Entry *temp = realloc(h->entries, (h->size + 1) * sizeof(Entry));
    if (temp == NULL)return;

    h->entries = temp;
    h->entries[h->size].symbol = symbol;
    h->entries[h->size].frequency = frequency;
    h->entries[h->size].index = h->size;
    h->entries[h->size].code = NULL;
    h->size++;
    invalidate(h);
}

int find_min(Node **nodes, int size) {
    int min = 0;

    for (int i = 1; i < size; i++) {
        if (nodes[i]->frequency < nodes[min]->frequency ||
            (nodes[i]->frequency == nodes[min]->frequency && nodes[i]->symbol < nodes[min]->symbol))
            min = i;
    }

    return min;
}

int generate(Node *node, Huffman *h, char *code, int depth) {
    if (node == NULL)return 1;

    if (node->left == NULL && node->right == NULL) {
        if (depth == 0) code[depth++] = '0';

        code[depth] = '\0';
        for (int i = 0; i < h->size; i++) {
            if (h->entries[i].symbol == node->symbol) {
                h->entries[i].code = malloc(depth + 1);

                if (h->entries[i].code == NULL)return 0;

                strcpy(h->entries[i].code, code);
                return 1;
            }
        }
        return 0;
    }

    code[depth] = '0';
    if (!generate(node->left, h, code, depth + 1))return 0;
    code[depth] = '1';
    return generate(node->right, h, code, depth + 1);
}

void calc(Huffman *h) {
    invalidate(h);
    if (h->size == 0)return;

    Node **nodes = malloc(h->size * sizeof(Node *));
    if (nodes == NULL)return;
    int count = 0;

    for (int i = 0; i < h->size; i++) {
        Node *node = malloc(sizeof(Node));

        if (node == NULL) {
            for (int j = 0; j < count; j++)
                free_tree(nodes[j]);

            free(nodes);
            return;
        }

        node->frequency = h->entries[i].frequency;
        node->index = h->entries[i].index;
        node->symbol = h->entries[i].symbol;
        node->left = NULL;
        node->right = NULL;
        nodes[count++] = node;
    }

    while (count > 1) {
        int min = find_min(nodes, count);
        Node *left = nodes[min];
        nodes[min] = nodes[--count];

        min = find_min(nodes, count);
        Node *right = nodes[min];
        nodes[min] = nodes[--count];

        Node *parent = malloc(sizeof(Node));

        if (parent == NULL) {
            free_tree(left);
            free_tree(right);

            for (int i = 0; i < count; i++)
                free_tree(nodes[i]);

            free(nodes);
            return;
        }

        parent->frequency = left->frequency + right->frequency;
        parent->index = left->index < right->index ? left->index : right->index;
        parent->symbol = '\0';
        parent->left = left;
        parent->right = right;
        nodes[count++] = parent;
    }

    h->root = nodes[0];
    free(nodes);

    char *code = malloc(h->size + 1);
    if (code == NULL) {
        invalidate(h);
        return;
    }

    if (!generate(h->root, h, code, 0))
        invalidate(h);

    free(code);
}

void print(Huffman *h) {
    for (int i = 0; i < h->size; i++) {
        for (int j = i + 1; j < h->size; j++) {
            if (h->entries[j].symbol < h->entries[i].symbol) {
                Entry temp = h->entries[i];
                h->entries[i] = h->entries[j];
                h->entries[j] = temp;
            }
        }
    }

    for (int i = 0; i < h->size; i++) {
        if (h->entries[i].code != NULL)
            printf("%c com frequencia %ld codificado como %s\n",
                   h->entries[i].symbol,
                   h->entries[i].frequency,
                   h->entries[i].code);
    }
}

void encode(Huffman *h, char *str) {
    if (h->root == NULL || str[0] == '\0')return;

    int total = 0;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        int found = 0;

        for (int j = 0; j < h->size; j++) {
            if (h->entries[j].symbol == str[i]) {
                total += strlen(h->entries[j].code);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Caractere nao encontrado: %c\n", str[i]);
            return;
        }
    }

    char *result = malloc(total + 1);
    if (result == NULL)return;
    result[0] = '\0';

    for (int i = 0; i < length; i++) {
        for (int j = 0; j < h->size; j++) {
            if (h->entries[j].symbol == str[i]) {
                strcat(result, h->entries[j].code);
                break;
            }
        }
    }

    int bits = 0;
    for (int n = h->size - 1; n > 0; n /= 2)
        bits++;

    if (bits == 0)bits = 1;
    printf("%s %.2f%% %.2f%%\n", result,
           (double) total / (length * 8) * 100,
           (double) total / (length * bits) * 100);
    free(result);
}

void decode(Huffman *h, char *bits) {
    if (h->root == NULL)return;

    Node *node = h->root;
    if (node->left == NULL && node->right == NULL) {
        for (int i = 0; bits[i]; i++) {
            if (bits[i] != '0') {
                printf("Sequencia invalida\n");
                return;
            }

            printf("%c", node->symbol);
        }

        printf("\n");
        return;
    }

    for (int i = 0; bits[i]; i++) {
        if (bits[i] == '0')
            node = node->left;
        else if (bits[i] == '1')
            node = node->right;
        else {
            printf("Sequencia invalida\n");
            return;
        }

        if (node == NULL) {
            printf("Sequencia invalida\n");
            return;
        }

        if (node->left == NULL && node->right == NULL) {
            printf("%c", node->symbol);
            node = h->root;
        }
    }

    if (node != h->root)
        printf("\nSequencia incompleta\n");
    else
        printf("\n");
}

void clear(Huffman *h) {
    invalidate(h);
    free(h->entries);

    h->entries = NULL;
    h->size = 0;
}

void destroy(Huffman *h) {
    if (h == NULL)return;

    clear(h);
    free(h);
}
