#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct node {
    int data;
    int count;
    struct node *child[MAX];
};

struct node* createNode(int x) {
    struct node *p = malloc(sizeof(struct node));

    p->data = x;
    p->count = 0;

    for(int i = 0; i < MAX; i++)
        p->child[i] = NULL;

    return p;
}

void addChild(struct node *parent, struct node *child) {
    if(parent->count < MAX) {
        parent->child[parent->count] = child;
        parent->count++;
    }
}

int main() {
    struct node *root = createNode(10);

    addChild(root, createNode(20));
    addChild(root, createNode(30));
    addChild(root, createNode(40));

    printf("Root: %d\n", root->data);

    for(int i = 0; i < root->count; i++)
        printf("%d ", root->child[i]->data);

    return 0;
}