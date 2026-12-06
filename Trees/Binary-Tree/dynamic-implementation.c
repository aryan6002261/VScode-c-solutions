#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node* create() {
    int x;

    printf("Enter data (-1 for no node): ");
    scanf("%d", &x);

    if(x == -1)
        return NULL;

    struct node *newnode;
    newnode = malloc(sizeof(struct node));

    newnode->data = x;

    printf("Enter left child of %d\n", x);
    newnode->left = create();

    printf("Enter right child of %d\n", x);
    newnode->right = create();

    return newnode;
}

void inorder(struct node *root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct node *root;

    root = create();

    printf("\nInorder Traversal: ");
    inorder(root);

    return 0;
}