#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "./trie.h"

bool load_trie(Trie *t, char *dst, FILE *dict);
bool handle_input(Trie *t);

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "No dictionary provided.\n");
        fprintf(stderr, "Usage: %s <dictionary>\n", argv[0]);
        return -1;
    }
    const char* filename = argv[1];
    FILE *source = fopen(filename, "r");
    if (!source) {
        fprintf(stderr, "Couldn't open '%s'", filename);
        perror(" ");
        return -1;
    }

    Trie trie = {0};
    if (!trie_init(&trie)) {
        return -1;
    }
    char *buffer = NULL; // 15 decided based on 'dict-100.txt'
    if(!load_trie(&trie, buffer, source)) {
        fprintf(stderr, "Coudln't insert to trie\n");
        return -1;
    }
    // trie_print(&trie);
    if(!handle_input(&trie)) return -1;
    trie_clear(&trie);
    fclose(source);
    free(buffer);
}

bool load_trie(Trie *t, char *dst, FILE *dict) {
    size_t capacity = 0;
    ssize_t length = 0;
    while ((length = getline(&dst, &capacity, dict)) != -1) {
        if (length > 0 && dst[length - 1] == '\n') {
            dst[length - 1] = '\0';
        }
        if(!trie_insert(t, dst)) {
            free(dst);
            return false;
        }
    }
    free(dst);
    return true;
}

bool handle_input(Trie *t) {
    if (!t) {
        fprintf(stderr, "No trie provided\n");
        return false;
    }
    while (true) {
        char *word = NULL;
        size_t capacity = 0;
        printf("\n > ");
        ssize_t length = getline(&word, &capacity, stdin);
        if (length < 0) {
            fprintf(stderr, "Failed to read user input\n");
            return false;
        }
        if (length == 1) {
            free(word);
            continue;
        }
        // printf("-> %s", word);
        if (length > 0 && word[length - 1] == '\n') {
            word[length - 1] = '\0';
        }
        if (word[0] == '.') {
            if (word[1] == 'q' || word[1] == 'e') {
                printf("exiting...\n");
                free(word);
                break;
            } else {
                printf("INVALID COMMAND\n");
                free(word);
                continue;
            }
        }
        for (ssize_t i = 0; i < length-1; i++) {
            if (!isalpha(word[i]) || word[i] == '\0') {
                printf("Invalid word, contains non-alphabetic characters: %c\n", word[i]);
                free(word);
                return false;
            }
        }
        trie_print_word(t, word);
        // if (trie_get(t, word)) {
        //     printf("FOUND!\n");
        // }
        free(word);
    }
    return true;
}
