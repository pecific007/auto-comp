#include "./trie.h"

int main() {
    Trie trie = {0};
    if (!trie_init(&trie)) return -1;
    if (!trie_insert(&trie, "Hello")) return -1;
    if (!trie_print(&trie)) return -1;
}
