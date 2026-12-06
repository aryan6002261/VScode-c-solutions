#include <stdio.h>
#include <stdlib.h>

#define T 3

struct BTreeNode {
    int keys[2*T - 1];
    struct BTreeNode *child[2*T];

    int n;
    int leaf;
};

struct BTreeNode* createNode(int leaf) {
    struct BTreeNode *newnode;

    newnode = malloc(sizeof(struct BTreeNode));

    newnode->n = 0;
    newnode->leaf = leaf;

    for(int i = 0; i < 2*T; i++)
        newnode->child[i] = NULL;

    return newnode;
}

int main() {
    struct BTreeNode *root;

    root = createNode(1);

    printf("B-Tree Initialized");

    return 0;
}