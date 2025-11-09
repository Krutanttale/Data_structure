#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define MAX_KEY_LENGTH 50

struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
};

struct TrieNode *getNode(void) {
    struct TrieNode *pNode = (struct TrieNode *)malloc(sizeof(struct TrieNode));
    pNode->isEndOfWord = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        pNode->children[i] = NULL;
    }
    return pNode;
}

void insert(struct TrieNode *root, const char *key) {
    struct TrieNode *pCrawl = root;
    for (int i = 0; key[i] != '\0'; i++) {
        int index = tolower(key[i]) - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) continue;

        if (!pCrawl->children[index]) {
            pCrawl->children[index] = getNode();
        }
        pCrawl = pCrawl->children[index];
    }
    pCrawl->isEndOfWord = 1;
}

int search(struct TrieNode *root, const char *key) {
    struct TrieNode *pCrawl = root;
    for (int i = 0; key[i] != '\0'; i++) {
        int index = tolower(key[i]) - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) return 0;

        if (!pCrawl->children[index]) {
            return 0;
        }
        pCrawl = pCrawl->children[index];
    }
    return (pCrawl != NULL && pCrawl->isEndOfWord);
}

int main() {
    const char *keys_to_insert[] = {"and", "ball", "book", "man", "mango"};
    int n = sizeof(keys_to_insert) / sizeof(keys_to_insert[0]);
    struct TrieNode *root = getNode();

    printf("Inserting keys: ");
    for (int i = 0; i < n; i++) {
        insert(root, keys_to_insert[i]);
        printf("%s ", keys_to_insert[i]);
    }
    printf("\n\n");

    const char *search_terms[] = {"mango", "man", "book", "apple", "Ball"};

    for (int i = 0; i < 5; i++) {
        if (search(root, search_terms[i])) {
            printf("Searching '%s': FOUND\n", search_terms[i]);
        } else {
            printf("Searching '%s': NOT FOUND\n", search_terms[i]);
        }
    }

    return 0;
}
