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
        }
    }
    return true;
}

bool trie_print(Trie *t) {
    fprintf(stderr, "\nPRINTINT!!!\n\n");
    bool ok = false;
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (t->children[i]) {
            printf("%c", (char) i + 'A');
            if (t->children[i]->isLast) printf("\n");
            ok = _trie_print(t->children[i]);
        }
    }
    return ok;
}

void _null_init_children(Node *n) {
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        n->children[i] = NULL;
    }
}

bool trie_init(Trie *t) {
    if (!t) {
        fprintf(stderr, "Trie init failed\n");
        return false;
    }
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        t->children[i] = NULL;
    }
    return true;
}

bool _node_insert(Node *node, const char *word, size_t w_len, size_t start) {
    size_t index = (size_t) toupper(word[start]) - 'A';
    if (node == NULL) {
        fprintf(stderr, "_INSERT: No node provided\n");
        return false;
    }
    if (w_len < start) {
        fprintf(stderr, "_INSERT: THIS SHOULDN'T HAPPEN\n");
        return false;
    }
    if (node->children[index] != NULL) {
        if (node->children[index]->isLast) node->children[index]->isLast = false;
        return _node_insert(node->children[index], word, w_len, start+1);
    }
    Node *n = malloc(sizeof(Node));
    if (!n) PERROR_N_ALLOC("_INSERT");
    _null_init_children(n);
    node->children[index] = n;
    if (start == w_len-1) {
        node->children[index]->isLast = true;
        return true;
    } else {
        node->children[index]->isLast = false;
    }
    return _node_insert(node->children[index], word, w_len, start+1);
}

bool trie_insert(Trie *t, const char *word) {
    if (trie_get(t, word)) return true;
    size_t index = (size_t) toupper(word[0]) - 'A';
    size_t word_len = strlen(word);
    char word_upper[word_len];
    for (size_t i = 0; i < word_len; i++) {
        word_upper[i] = toupper(word[i]);
    }
    if (index >= MAX_DATA_LEN) {
        fprintf(stderr, "INSERT: OVERFLOW!!\n");
        return false;
    }
    if (t->children[index] != NULL) {
        return _node_insert( t->children[index], word_upper, word_len, 1);
    }
    Node *n = malloc(sizeof(Node));
    if (!n) {
        PERROR_N_ALLOC("INSERT");
        return false;
    }
    if (strlen(word) == 1) n->isLast = true;
    else n->isLast = false;
    _null_init_children(n);
    t->children[index] = n;
    return _node_insert( t->children[index], word_upper, word_len, 1);
}

bool _trie_get(Node *n, const char *word, size_t start) {
    if (!n) {
        fprintf(stderr, "_GET: No trie provided\n");
        return false;
    }
    size_t w_len = strlen(word);
    size_t index = (size_t) toupper(word[start]) - 'A';
    if (start > w_len) {
        fprintf(stderr, "_GET: The word %s isn't inserted here! index > len\n", word);
        return false;
    }
    if (start == w_len-1) {
        return true;
    }
    if (!n->children[index]) {
        fprintf(stderr, "_GET: The word %s isn't inserted here.\n", word);
        return false;
    }
    return _trie_get(n->children[index], word, start+1);
}

bool trie_get(Trie *t, const char *word) {
    if (!t) {
        fprintf(stderr, "GET: No trie provided\n");
        return false;
    }

    size_t index = (size_t) toupper(word[0]) - 'A';
    if (!t->children[index]) {
        fprintf(stderr, "GET: The word %s isn't inserted here.\n", word);
        return false;
    }

    return _trie_get(t->children[index], word, 1);
}

bool _trie_clear(Node *n) {
    bool ok = false;
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (n->children[i]) {
            if (n->children[i]->isLast) {
                free(n->children[i]);
                n->children[i] = NULL;
                return true;
            } else {
                ok = _trie_clear(n->children[i]);
                free(n->children[i]);
                n->children[i] = NULL;
            }
        }
    }
    return ok;
}

bool trie_clear  (Trie *t) {
    bool ok = false;
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (t->children[i]) {
            ok = _trie_clear(t->children[i]);
            free(t->children[i]);
        }
    }
    return ok;
}
