#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int height;
};

int search(struct node *root, int key) {
    if(root == NULL)
        return 0;

    if(root->data == key)
        return 1;

    if(key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

int main() {
    // Example tree
    struct node *root, *a, *b;

    root = malloc(sizeof(struct node));
    a = malloc(sizeof(struct node));
    b = malloc(sizeof(struct node));

    root->data = 20;
    root->left = a;
    root->right = b;

    a->data = 10;
    a->left = a->right = NULL;

    b->data = 30;
    b->left = b->right = NULL;

    int key;

    printf("Enter element: ");
    scanf("%d", &key);

    if(search(root, key))
        printf("Element Found");
    else
        printf("Element Not Found");

    return 0;
}