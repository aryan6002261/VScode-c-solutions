#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int height;
};

int height(struct node *root) {
    if(root == NULL)
        return 0;
    return root->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct node* leftRotate(struct node *x) {
    struct node *y = x->right;
    struct node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left),
                    height(x->right)) + 1;

    y->height = max(height(y->left),
                    height(y->right)) + 1;

    return y;
}

int main() {
    struct node *root, *a, *b;

    root = malloc(sizeof(struct node));
    a = malloc(sizeof(struct node));
    b = malloc(sizeof(struct node));

    root->data = 10;
    root->left = NULL;
    root->right = a;
    root->height = 3;

    a->data = 20;
    a->left = NULL;
    a->right = b;
    a->height = 2;

    b->data = 30;
    b->left = b->right = NULL;
    b->height = 1;

    root = leftRotate(root);

    printf("New Root = %d", root->data);

    return 0;
}