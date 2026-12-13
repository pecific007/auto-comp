#include "./trie.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BREAK asm("int3")

void _node_print(Node *n, size_t start) {
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (n->children[i]) {
            bool isEmpty = false;
            for (int j = 0; j < MAX_DATA_LEN; j++) {
                if (n->children[i]->children[j]) {
                    isEmpty = true;
                }
            }
            if (isEmpty) {
                printf("\n");
            }
            for (size_t j = 0; j < start; j++) printf(" ");
            printf("%c -- %i", (char) i + 'A', i);
            if (n->children[i]->isLast) {
                printf(" | ");
            }
            _node_print(n->children[i], start+1);
        }
    }
}

// For debugging only!
void trie_print(Trie *t) {
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (t->children[i]) {
            printf("\n%c (WORD)", (char) i + 'A');
            if (t->children[i]->isLast) printf("\n");
            _node_print(t->children[i], 1);
        }
    }
    printf("\n");
}

bool _node_print_word(Node *n, const char *word, size_t start) {
    // BREAK;
    size_t w_len = strlen(word);
    if (start < w_len) {
        for (size_t i = start; i < w_len; i++) {
            size_t index = (size_t) word[i] - 'A';
            if (n->children[index]) {
                printf("%c", (char) index + 'A');
                if(!_node_print_word(n->children[index], word, start+1)) {
                    printf("FALSE!!\n");
                    return false;
                }
            }
        }
    } else {
        char *buffer = calloc(1, sizeof(char) * w_len + 2);
        for (size_t i = 0; i < MAX_DATA_LEN; i++) {
            if (n->children[i]) {
                char c = (char) i + 'A';
                snprintf(buffer, w_len+2, "%s%c", word, c);
                if (n->children[i]->isLast) {
                    printf("\n%s", buffer);
                }
                _node_print_word(n->children[i], buffer, start+1);
            }
        }
        free(buffer);
    }
    return true;
}

void trie_print_word(Trie *t, const char *word) {
    size_t w_len = strlen(word);
    if (w_len <= 1) return;
    char word_upper[w_len+1];
    for (size_t i = 0; i < w_len; i++) {
        if (!isalpha(word[i])) return;
        word_upper[i] = toupper(word[i]);
    }
    word_upper[w_len] = '\0';
    // printf("%s\n", word);
        size_t index = (size_t) word_upper[0] - 'A';
    if (t->children[index]) {
        // printf("-- %c\n", (char)index);
        printf("%c", (char) index + 'A');
        // if (t->children[i]->isLast) printf("\n");
        _node_print_word(t->children[index], word_upper, 1);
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
    if (w_len <= start) {
        fprintf(stderr, "_INSERT: THIS SHOULDN'T HAPPEN\n");
        return false;
    }
    if (node->children[index] != NULL) {
        // if (node->children[index]->isLast) node->children[index]->isLast = false;
        return _node_insert(node->children[index], word, w_len, start+1);
    }
    Node *n = calloc(1, sizeof(Node));
    if (!n) {
        perror("_INSERT: Couldn't allocate new node");
        return false;
    }
    n->isLast = false;
    node->children[index] = n;
    if (start == w_len-1) {
        node->children[index]->isLast = true;
        return true;
    }
    return _node_insert(node->children[index], word, w_len, start+1);
}

bool trie_insert(Trie *t, const char *word) {
    if (strlen(word) < 1) {
        fprintf(stderr, "INSERT: Please enter a longer word! The smallest word is at least two chars.");
        return false;
    }
    if (trie_get(t, word)) return true;
    size_t index = (size_t) toupper(word[0]) - 'A';
    size_t word_len = strlen(word);
    char word_upper[word_len];
    for (size_t i = 0; i < word_len; i++) {
        if (!isalpha(word[i])) {
            fprintf(stderr, "INSERT: Invalid word, contains non-alphabetic characters.\n");
            return false;
        }
        word_upper[i] = toupper(word[i]);
    }
    if (index >= MAX_DATA_LEN) {
        fprintf(stderr, "INSERT: OVERFLOW!!\n");
        return false;
    }
    if (t->children[index] != NULL) {
        return _node_insert( t->children[index], word_upper, word_len, 1);
    }
    Node *n = calloc(1, sizeof(Node));
    if (!n) {
        perror("INSERT: Couldn't allocate new node");
        return false;
    }
    n->isLast = false;
    t->children[index] = n;
    return _node_insert( t->children[index], word_upper, word_len, 1);
}

// Not really useful tbh
bool _node_get(Node *n, const char *word, size_t start) {
    if (!n) {
        fprintf(stderr, "_GET: No trie provided\n");
        return false;
    }
    size_t w_len = strlen(word);
    size_t index = (size_t) toupper(word[start]) - 'A';
    if (start >= w_len) {
        return false;
    }
    if (start == w_len-1) {
        return true;
    }
    if (!n->children[index]) {
        return false;
    }
    return _node_get(n->children[index], word, start+1);
}

bool trie_get(Trie *t, const char *word) {
    if (!t) {
        fprintf(stderr, "GET: No trie provided\n");
        return false;
    }
    size_t w_len = strlen(word);
    if (w_len <= 1) {
        fprintf(stderr, "GET: Word must be at least 2 chars long.\n");
        return false;
    }
    for (size_t i = 0; i < w_len; i++) {
        if (!isalpha(word[i])) {
            fprintf(stderr, "GET: Invalid word, contains non-alphabetic characters.\n");
            return false;
        }
    }
    size_t index = (size_t) toupper(word[0]) - 'A';
    if (!t->children[index]) {
        return false;
    }

    return _node_get(t->children[index], word, 1);
}

void _node_clear(Node *n) {
    bool isEmpty = true;
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (n->children[i]) {
            _node_clear(n->children[i]);
            free(n->children[i]);
            n->children[i] = NULL;
        } else isEmpty = false;
    }
    if (isEmpty) {
        return;
    }
    return;
}

void trie_clear(Trie *t) {
    for (int i = 0; i < MAX_DATA_LEN; i++) {
        if (t->children[i]) {
            _node_clear(t->children[i]);
            free(t->children[i]);
        }
    }
}
