#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node* insert(struct node *root, int x) {
    if(root == NULL) {
        struct node *newnode;
        newnode = malloc(sizeof(struct node));

        newnode->data = x;
        newnode->left = NULL;
        newnode->right = NULL;

        return newnode;
    }

    if(x < root->data)
        root->left = insert(root->left, x);

    else if(x > root->data)
        root->right = insert(root->right, x);

    return root;
}

void inorder(struct node *root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct node *root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);

    printf("BST Inorder: ");
    inorder(root);

    return 0;
}