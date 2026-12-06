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

    return (lh > rh ? lh : rh) + 1;
}

int main() {
    struct node *root, *a, *b;

    root = malloc(sizeof(struct node));
    a = malloc(sizeof(struct node));
    b = malloc(sizeof(struct node));

    root->data = 50;
    root->left = a;
    root->right = b;

    a->data = 30;
    a->left = a->right = NULL;

    b->data = 70;
    b->left = b->right = NULL;

    printf("Height = %d", height(root));

    return 0;
}