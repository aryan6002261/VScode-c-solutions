#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int height;
};

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct node* createNode(int x) {
    struct node *newnode;

    newnode = malloc(sizeof(struct node));

    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->height = 1;

    return newnode;
}

int main() {
    struct node *root;

    root = createNode(30);

    printf("AVL Tree Initialized");
    printf("\nRoot = %d", root->data);
    printf("\nHeight = %d", root->height);

    return 0;
}