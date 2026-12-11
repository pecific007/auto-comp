#include <stdio.h>
#include "./trie.h"

int main() {
    Trie trie = {0};
    if (!trie_init(&trie)) return -1;
    else printf("INITIALIZED TRIE");
    if (!trie_insert(&trie, "hello")) return -1;
    else printf("INSERTED: hello\n");
    if (!trie_print(&trie)) return -1;
    if (!trie_get(&trie, "HELLO")) printf("NOT FOUND HELLO!!\n");
    else printf("FOUND HELLO!!\n");
    if (!trie_get(&trie, "helloworld")) printf("NOT FOUND helloworld!!\n");
    else printf("FOUND!! helloworld\n");
    if (!trie_get(&trie, "CAT")) printf("NOT FOUND CAT!!\n");
    else printf("FOUND CAT!!\n");
    if (!trie_insert(&trie, "helloworld")) return -1;
    else printf("INSERTED: helloworld\n");
    if (!trie_get(&trie, "helloworld")) printf("NOT FOUND!! helloworld\n");
    else printf("FOUND helloworld!!\n");
    if (!trie_insert(&trie, "cat")) return -1;
    else printf("INSERTED: cat\n");
    if (!trie_get(&trie, "cat")) printf("NOT FOUND!! cat\n");
    else printf("FOUND cat!!\n");
    if (!trie_print(&trie)) return -1;
    if (!trie_insert(&trie, "hello")) return -1;
    else printf("INSERTED: hello\n");
    if (!trie_print(&trie)) return -1;
    if (!trie_clear(&trie)) return -1;
}
