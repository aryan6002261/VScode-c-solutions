#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

int countNodes(struct node *root) {
    if(root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

int countLeaf(struct node *root) {
    if(root == NULL)
        return 0;

    if(root->left == NULL && root->right == NULL)
        return 1;

    return countLeaf(root->left)
         + countLeaf(root->right);
}

int countNonLeaf(struct node *root) {
    if(root == NULL)
        return 0;

    if(root->left == NULL && root->right == NULL)
        return 0;

    return 1 + countNonLeaf(root->left)
             + countNonLeaf(root->right);
}

int main() {
    struct node *root, *a, *b;

    root = malloc(sizeof(struct node));
    a = malloc(sizeof(struct node));
    b = malloc(sizeof(struct node));

    root->data = 1;
    root->left = a;
    root->right = b;

    a->data = 2;
    a->left = NULL;
    a->right = NULL;

    b->data = 3;
    b->left = NULL;
    b->right = NULL;

    printf("Total Nodes = %d\n", countNodes(root));
    printf("Leaf Nodes = %d\n", countLeaf(root));
    printf("Non-Leaf Nodes = %d\n", countNonLeaf(root));

    return 0;
}