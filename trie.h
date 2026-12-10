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

bool trie_print(Trie *t);
bool word_exists(Trie *t, const char *c);
bool trie_init(Trie *t);
bool trie_insert(Trie *t, const char *c);
bool trie_remove(Trie *t, const char *c);
bool trie_remove_char(Trie *t, const char c);
bool trie_get(Trie *t, const char *src, const char *dst);
bool trie_clear(Trie *t);

#endif // TRIE_H
