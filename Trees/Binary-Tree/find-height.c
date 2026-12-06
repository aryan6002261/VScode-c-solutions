#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

int height(struct node *root) {
    if(root == NULL)
        return 0;

    int lh = height(root->left);
    int rh = height(root->right);

    if(lh > rh)
        return lh + 1;
    else
        return rh + 1;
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

    printf("Height of Tree = %d", height(root));

    return 0;
}