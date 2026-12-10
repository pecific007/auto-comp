#include "./trie.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    size_t w_size;
    size_t start;
    Node *node;
    const char *word;
} Meta_t;

#define BREAK asm("int3")

#define PERROR_N_ALLOC(func) \
do { \
    fprintf(stderr, "%s [%s:%d] ", func, __FILE__, __LINE__), \
    perror(": Couldn't allocate new node"); \
    return false; \
} while (0)

bool _trie_print(Node *n) {
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (n->children[i]) {
            printf("%c", (char) i + 'A');
            if (n->children[i]->isLast) printf("\n");
            return _trie_print(n->children[i]);
        } else {
            printf("NULL %i\n", i);
        }
    }
    return true;
}

bool trie_print(Trie *t) {
    fprintf(stderr, "\nPRINTINT!!!\n\n");
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (t->children[i]) {
            printf("%c", (char) i + 'A');
            if (t->children[i]->isLast) printf("\n");
            return _trie_print(t->children[i]);
        } else {
            printf("NULL %i\n", i);
        }
    }
    return true;
}

void _null_init_children(Trie *t, Node *n) {
    if (t != NULL) {
        for (int i = 0; i < MAX_DATA_LEN; i++) {
            t->children[i] = NULL;
        }
    } else if (n != NULL) {
        for (int i = 0; i < MAX_DATA_LEN; i++) {
            n->children[i] = NULL;
        }
    }
}

bool trie_init(Trie *t) {
    if (!t) {
        fprintf(stderr, "Trie init failed\n");
        return false;
    }
    _null_init_children(t, NULL);
    return true;
}

bool _node_insert(Node *node, const char *word, size_t w_len, size_t start) {
    size_t index = (size_t) toupper(word[start]) - 'A';
    fprintf(stderr, "_INSERT: start:%zu w_len:%zu index:%zu\n", start, w_len, index);
    if (node == NULL) {
        fprintf(stderr, "_INSERT: No node provided\n");
        return false;
    }
    if (w_len < start) {
        fprintf(stderr, "_INSERT: THIS SHOULDN'T HAPPEN\n");
        return false;
    }
    if (node->children[index] != NULL) {
        fprintf(stderr, "_INSERT: ITS NOT NULL\n");
        return _node_insert(node->children[index], word, w_len, start+1);
    }
    Node *n = malloc(sizeof(Node));
    if (!n) PERROR_N_ALLOC("_INSERT");
    fprintf(stderr, "_INSERT: %p %p %zu\n", node, n, start + 'A');
    _null_init_children(NULL, n->children[index]);
    node->children[index] = n;
    if (start == w_len-1) {
        fprintf(stderr, "LAST!!!\n");
        node->children[index]->isLast = true;
        return true;
    }
    fprintf(stderr, "_INSERT: %p \n", node->children[index]);
    return _node_insert(node->children[index], word, w_len, start+1);
}

bool trie_insert(Trie *t, const char *word) {
    fprintf(stderr, "INSERT: BEGIN\n");
    size_t index = (size_t) toupper(word[0]) - 'A';
    size_t word_len = strlen(word);
    char word_upper[word_len];
    for (int i = 0; i < word_len; i++) {
        word_upper[i] = toupper(word[i]);
    }
    if (index >= MAX_DATA_LEN) {
        fprintf(stderr, "INSERT: OVERFLOW!!\n");
        return false;
    }
    if (t->children[index] != NULL) {
        fprintf(stderr,"IT'S NOT NULL");
        return _node_insert( t->children[index], word_upper, word_len, 1);
    }
    Node *n = malloc(sizeof(Node));
    if (!n) {
        PERROR_N_ALLOC("INSERT");
        return false;
    }
    _null_init_children(NULL, n->children[index]);
    t->children[index] = n;
    fprintf(stderr,"INSERT: %p %p %zu\n", t->children[index], n, index);
    return _node_insert( t->children[index], word_upper, word_len, 1);
}
