#include <stdio.h>
#include <stdlib.h>

#define T 3

struct BTreeNode {
    int keys[2*T-1];
    struct BTreeNode *child[2*T];
    int n, leaf;
};

struct BTreeNode* createNode(int leaf) {
    struct BTreeNode *p = malloc(sizeof(struct BTreeNode));

    p->n = 0;
    p->leaf = leaf;

    for(int i = 0; i < 2*T; i++)
        p->child[i] = NULL;

    return p;
}

// Split full child
void splitChild(struct BTreeNode *parent,
                int i,
                struct BTreeNode *y) {

    struct BTreeNode *z = createNode(y->leaf);

    z->n = T - 1;

    // Copy last T-1 keys
    for(int j = 0; j < T-1; j++)
        z->keys[j] = y->keys[j+T];

    // Copy last T children
    if(y->leaf == 0) {
        for(int j = 0; j < T; j++)
            z->child[j] = y->child[j+T];
    }

    y->n = T - 1;

    // Shift parent's children
    for(int j = parent->n; j >= i+1; j--)
        parent->child[j+1] = parent->child[j];

    parent->child[i+1] = z;

    // Shift parent's keys
    for(int j = parent->n-1; j >= i; j--)
        parent->keys[j+1] = parent->keys[j];

    // Move middle key to parent
    parent->keys[i] = y->keys[T-1];

    parent->n++;
}

// Insert into non-full node
void insertNonFull(struct BTreeNode *root, int key) {
    int i = root->n - 1;

    if(root->leaf) {

        while(i >= 0 && key < root->keys[i]) {
            root->keys[i+1] = root->keys[i];
            i--;
        }

        root->keys[i+1] = key;
        root->n++;
    }

    else {

        while(i >= 0 && key < root->keys[i])
            i--;

        i++;

        if(root->child[i]->n == 2*T-1) {

            splitChild(root, i, root->child[i]);

            if(key > root->keys[i])
                i++;
        }

        insertNonFull(root->child[i], key);
    }
}

// Main insertion
void insert(struct BTreeNode **root, int key) {

    if(*root == NULL) {
        *root = createNode(1);
        (*root)->keys[0] = key;
        (*root)->n = 1;
        return;
    }

    struct BTreeNode *r = *root;

    if(r->n == 2*T-1) {

        struct BTreeNode *s = createNode(0);

        s->child[0] = r;

        splitChild(s, 0, r);

        int i = 0;

        if(key > s->keys[0])
            i++;

        insertNonFull(s->child[i], key);

        *root = s;
    }

    else {
        insertNonFull(r, key);
    }
}

void traverse(struct BTreeNode *root) {
    if(root == NULL)
        return;

    int i;

    for(i = 0; i < root->n; i++) {
        if(!root->leaf)
            traverse(root->child[i]);

        printf("%d ", root->keys[i]);
    }

    if(!root->leaf)
        traverse(root->child[i]);
}

int main() {
    struct BTreeNode *root = NULL;

    int n, x;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("Enter element: ");
        scanf("%d", &x);

        insert(&root, x);
    }

    printf("B-Tree Traversal: ");
    traverse(root);

    return 0;
}