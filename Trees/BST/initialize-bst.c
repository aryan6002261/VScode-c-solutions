#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node* createNode(int x) {
    struct node *newnode;

    newnode = malloc(sizeof(struct node));

    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

int main() {
    struct node *root;

    root = createNode(50);
    root->left = createNode(30);
    root->right = createNode(70);

    printf("BST Initialized");

    return 0;
}