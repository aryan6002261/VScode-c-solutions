#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

void findPreSuc(struct node *root,
                struct node **pre,
                struct node **suc,
                int key) {

    if(root == NULL)
        return;

    if(root->data == key) {
        if(root->left != NULL) {
            struct node *temp = root->left;

            while(temp->right != NULL)
                temp = temp->right;

            *pre = temp;
        }

        if(root->right != NULL) {
            struct node *temp = root->right;

            while(temp->left != NULL)
                temp = temp->left;

            *suc = temp;
        }

        return;
    }

    if(key < root->data) {
        *suc = root;
        findPreSuc(root->left, pre, suc, key);
    }
    else {
        *pre = root;
        findPreSuc(root->right, pre, suc, key);
    }
}

int main() {
    struct node *root, *a, *b, *c, *d;

    root = malloc(sizeof(struct node));
    a = malloc(sizeof(struct node));
    b = malloc(sizeof(struct node));
    c = malloc(sizeof(struct node));
    d = malloc(sizeof(struct node));

    root->data = 50;
    root->left = a;
    root->right = b;

    a->data = 30;
    a->left = c;
    a->right = d;

    b->data = 70;
    b->left = b->right = NULL;

    c->data = 20;
    c->left = c->right = NULL;

    d->data = 40;
    d->left = d->right = NULL;

    struct node *pre = NULL;
    struct node *suc = NULL;

    findPreSuc(root, &pre, &suc, 30);

    if(pre != NULL)
        printf("Predecessor = %d\n", pre->data);

    if(suc != NULL)
        printf("Successor = %d\n", suc->data);

    return 0;
}