#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node* findMin(struct node *root) {
    if(root == NULL)
        return NULL;

    while(root->left != NULL)
        root = root->left;

    return root;
}

struct node* findMax(struct node *root) {
    if(root == NULL)
        return NULL;

    while(root->right != NULL)
        root = root->right;

    return root;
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

    printf("Minimum = %d\n", findMin(root)->data);
    printf("Maximum = %d\n", findMax(root)->data);

    return 0;
}