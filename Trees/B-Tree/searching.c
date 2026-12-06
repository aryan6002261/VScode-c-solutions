#include <stdio.h>
#include <stdlib.h>

#define T 3

struct BTreeNode {
    int keys[2*T-1];
    struct BTreeNode *child[2*T];
    int n, leaf;
};

struct BTreeNode* createNode(int leaf) {
    struct BTreeNode *p = malloc(sizeof(struct BTreeNode));

    p->n = 0;
    p->leaf = leaf;

    for(int i = 0; i < 2*T; i++)
        p->child[i] = NULL;

    return p;
}

int search(struct BTreeNode *root, int key) {
    if(root == NULL)
        return 0;

    int i = 0;

    while(i < root->n && key > root->keys[i])
        i++;

    if(i < root->n && key == root->keys[i])
        return 1;

    if(root->leaf)
        return 0;

    return search(root->child[i], key);
}

int main() {
    struct BTreeNode *root = createNode(1);

    root->keys[0] = 10;
    root->keys[1] = 20;
    root->keys[2] = 30;
    root->n = 3;

    int key;

    printf("Enter key: ");
    scanf("%d", &key);

    if(search(root, key))
        printf("Element Found");
    else
        printf("Element Not Found");

    return 0;
}