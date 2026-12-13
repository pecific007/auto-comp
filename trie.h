#pragma once

#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>
#include <stdlib.h>

#define MAX_DATA_LEN 26

typedef struct Node {
    bool isLast;
    struct Node *children[MAX_DATA_LEN];
} Node;

typedef struct {
    Node *children[MAX_DATA_LEN];
} Trie;

void trie_print  (Trie *t);
bool trie_init   (Trie *t);
bool trie_insert (Trie *t, const char *word);
bool trie_get    (Trie *t, const char *word);
void trie_print_word(Trie *t, const char *word);
void trie_clear  (Trie *t);

#endif // TRIE_H
