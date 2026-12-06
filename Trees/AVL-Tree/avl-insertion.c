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

    return height(root->left) -
           height(root->right);
}

struct node* createNode(int x) {
    struct node *newnode = malloc(sizeof(struct node));

    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->height = 1;

    return newnode;
}

// Right Rotation (LL)
struct node* rightRotate(struct node *y) {
    struct node *x = y->left;
    struct node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left),
                    height(y->right)) + 1;

    x->height = max(height(x->left),
                    height(x->right)) + 1;

    return x;
}

// Left Rotation (RR)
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

// AVL Insertion
struct node* insert(struct node *root, int key) {

    if(root == NULL)
        return createNode(key);

    if(key < root->data)
        root->left = insert(root->left, key);

    else if(key > root->data)
        root->right = insert(root->right, key);

    else
        return root;

    // Update height
    root->height = 1 + max(height(root->left),
                           height(root->right));

    // Calculate balance factor
    int balance = getBalance(root);

    // LL Case
    if(balance > 1 && key < root->left->data)
        return rightRotate(root);

    // RR Case
    if(balance < -1 && key > root->right->data)
        return leftRotate(root);

    // LR Case
    if(balance > 1 && key > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if(balance < -1 && key < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Inorder Traversal
void inorder(struct node *root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct node *root = NULL;
    int n, x;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &x);

        root = insert(root, x);
    }

    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nRoot = %d", root->data);

    return 0;
}