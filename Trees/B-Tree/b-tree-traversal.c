#include <stdio.h>
#include <stdlib.h>

#define T 3

struct BTreeNode {
    int keys[2*T-1];
    struct BTreeNode *child[2*T];
    int n, leaf;
};

void traverse(struct BTreeNode *root) {
    if(root == NULL)
        return;

    int i;

    for(i = 0; i < root->n; i++) {
        if(root->leaf == 0)
            traverse(root->child[i]);

        printf("%d ", root->keys[i]);
    }

    if(root->leaf == 0)
        traverse(root->child[i]);
}

int main() {
    struct BTreeNode *root = malloc(sizeof(struct BTreeNode));

    root->n = 3;
    root->leaf = 1;

    root->keys[0] = 10;
    root->keys[1] = 20;
    root->keys[2] = 30;

    traverse(root);

    return 0;
}