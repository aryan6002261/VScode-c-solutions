#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

int search(struct node *root, int key) {
    if(root == NULL)
        return 0;

    if(root->data == key)
        return 1;

    return search(root->left, key) ||
           search(root->right, key);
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

    int key;

    printf("Enter element to search: ");
    scanf("%d", &key);

    if(search(root, key))
        printf("Element Found");
    else
        printf("Element Not Found");

    return 0;
}