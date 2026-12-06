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

struct node* createNode(int x) {
    struct node *newnode = malloc(sizeof(struct node));

    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->height = 1;

    return newnode;
}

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

struct node* minValue(struct node *root) {
    struct node *temp = root;

    while(temp->left != NULL)
        temp = temp->left;

    return temp;
}

struct node* deleteNode(struct node *root, int key) {

    if(root == NULL)
        return root;

    // Normal BST deletion
    if(key < root->data)
        root->left = deleteNode(root->left, key);

    else if(key > root->data)
        root->right = deleteNode(root->right, key);

    else {
        // No child or one child
        if(root->left == NULL || root->right == NULL) {
            struct node *temp;

            if(root->left != NULL)
                temp = root->left;
            else
                temp = root->right;

            if(temp == NULL) {
                free(root);
                return NULL;
            }
            else {
                struct node *old = root;
                root = temp;
                free(old);
            }
        }

        // Two children
        else {
            struct node *temp = minValue(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right,
                                     temp->data);
        }
    }

    if(root == NULL)
        return root;

    // Update height
    root->height = 1 + max(height(root->left),
                           height(root->right));

    int balance = getBalance(root);

    // LL Case
    if(balance > 1 &&
       getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR Case
    if(balance > 1 &&
       getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR Case
    if(balance < -1 &&
       getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL Case
    if(balance < -1 &&
       getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

struct node* insert(struct node *root, int key) {
    if(root == NULL)
        return createNode(key);

    if(key < root->data)
        root->left = insert(root->left, key);
    else if(key > root->data)
        root->right = insert(root->right, key);
    else
        return root;

    root->height = 1 + max(height(root->left),
                           height(root->right));

    int balance = getBalance(root);

    if(balance > 1 && key < root->left->data)
        return rightRotate(root);

    if(balance < -1 && key > root->right->data)
        return leftRotate(root);

    if(balance > 1 && key > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && key < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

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
    int n, x, key;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        scanf("%d", &x);
        root = insert(root, x);
    }

    printf("Before deletion: ");
    inorder(root);

    printf("\nEnter element to delete: ");
    scanf("%d", &key);

    root = deleteNode(root, key);

    printf("After deletion: ");
    inorder(root);

    return 0;
}