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

int height(struct node *root) {
    if(root == NULL)
        return 0;

    return root->height;
}

int getBalance(struct node *root) {
    if(root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

int main() {
    struct node *root = malloc(sizeof(struct node));

    root->data = 30;
    root->left = NULL;
    root->right = NULL;
    root->height = 1;

    printf("Height = %d\n", height(root));
    printf("Balance Factor = %d", getBalance(root));

    return 0;
}