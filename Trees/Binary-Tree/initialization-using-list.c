#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

int main() {
    struct node *root, *n2, *n3;

    root = (struct node*)malloc(sizeof(struct node));
    n2 = (struct node*)malloc(sizeof(struct node));
    n3 = (struct node*)malloc(sizeof(struct node));

    root->data = 1;
    root->left = n2;
    root->right = n3;

    n2->data = 2;
    n2->left = NULL;
    n2->right = NULL;

    n3->data = 3;
    n3->left = NULL;
    n3->right = NULL;

    printf("Root = %d\n", root->data);
    printf("Left Child = %d\n", root->left->data);
    printf("Right Child = %d\n", root->right->data);

    return 0;
}