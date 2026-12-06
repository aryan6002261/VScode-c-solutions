#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256
#define SIZE 10000

// Huffman Tree Node
struct node {
    char data;
    int freq;

    struct node *left;
    struct node *right;
};

// Min Heap
struct MinHeap {
    struct node *arr[MAX];
    int size;
};

// Store Huffman codes
char codes[MAX][MAX];

// Create a new node
struct node* createNode(char data, int freq) {
    struct node *newnode =
        (struct node*)malloc(sizeof(struct node));

    newnode->data = data;
    newnode->freq = freq;

    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

// Swap two nodes
void swap(struct node **a, struct node **b) {
    struct node *temp = *a;
    *a = *b;
    *b = temp;
}

// Insert into Min Heap
void insert(struct MinHeap *h, struct node *p) {
    if(h->size >= MAX)
        return;

    int i = h->size;
    h->arr[i] = p;
    h->size++;

    while(i > 0 &&
          h->arr[(i-1)/2]->freq > h->arr[i]->freq) {

        swap(&h->arr[i], &h->arr[(i-1)/2]);

        i = (i-1)/2;
    }
}

// Heapify down
void heapify(struct MinHeap *h, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if(left < h->size &&
       h->arr[left]->freq < h->arr[smallest]->freq)
        smallest = left;

    if(right < h->size &&
       h->arr[right]->freq < h->arr[smallest]->freq)
        smallest = right;

    if(smallest != i) {
        swap(&h->arr[i], &h->arr[smallest]);
        heapify(h, smallest);
    }
}

// Extract minimum frequency node
struct node* extractMin(struct MinHeap *h) {
    if(h->size == 0)
        return NULL;

    struct node *min = h->arr[0];

    h->size--;

    if(h->size > 0) {
        h->arr[0] = h->arr[h->size];
        heapify(h, 0);
    }

    return min;
}

// Build Huffman Tree
struct node* buildHuffman(char ch[], int freq[], int n) {

    struct MinHeap h;
    h.size = 0;

    // Insert all characters
    for(int i = 0; i < n; i++) {
        insert(&h, createNode(ch[i], freq[i]));
    }

    // Combine two minimum nodes
    while(h.size > 1) {

        struct node *left = extractMin(&h);
        struct node *right = extractMin(&h);

        struct node *parent =
            createNode('$', left->freq + right->freq);

        parent->left = left;
        parent->right = right;

        insert(&h, parent);
    }

    return extractMin(&h);
}

// Generate Huffman Codes
void generateCodes(struct node *root,
                   char code[], int top) {

    if(root == NULL)
        return;

    // Leaf node
    if(root->left == NULL &&
       root->right == NULL) {

        if(top == 0)
            code[top++] = '0';

        code[top] = '\0';

        strcpy(codes[(unsigned char)root->data], code);

        return;
    }

    // Left = 0
    if(root->left != NULL) {
        code[top] = '0';
        generateCodes(root->left, code, top+1);
    }

    // Right = 1
    if(root->right != NULL) {
        code[top] = '1';
        generateCodes(root->right, code, top+1);
    }
}

// Display Huffman Codes
void displayCodes(char ch[], int freq[], int n) {

    printf("\nCharacter\tFrequency\tCode\n");

    for(int i = 0; i < n; i++) {
        printf("%c\t\t%d\t\t%s\n",
               ch[i], freq[i],
               codes[(unsigned char)ch[i]]);
    }
}

// Encode message
int encode(char message[], char encoded[]) {

    encoded[0] = '\0';

    for(int i = 0; message[i] != '\0'; i++) {

        unsigned char c = (unsigned char)message[i];

        if(codes[c][0] == '\0')
            return 0;

        if(strlen(encoded) + strlen(codes[c]) >= SIZE)
            return 0;

        strcat(encoded, codes[c]);
    }

    return 1;
}

// Decode message
int decode(struct node *root, char encoded[],
           char decoded[]) {

    struct node *current = root;
    int j = 0;

    // Special case: only one character
    if(root->left == NULL && root->right == NULL) {
        for(int i = 0; encoded[i] != '\0'; i++) {
            if(encoded[i] != '0')
                return 0;

            if(j >= SIZE-1)
                return 0;

            decoded[j++] = root->data;
        }

        decoded[j] = '\0';
        return 1;
    }

    for(int i = 0; encoded[i] != '\0'; i++) {

        if(encoded[i] == '0')
            current = current->left;

        else if(encoded[i] == '1')
            current = current->right;

        else
            return 0;

        if(current == NULL)
            return 0;

        // Reached leaf
        if(current->left == NULL &&
           current->right == NULL) {

            if(j >= SIZE-1)
                return 0;

            decoded[j++] = current->data;

            current = root;
        }
    }

    // Input must end at root
    if(current != root)
        return 0;

    decoded[j] = '\0';

    return 1;
}

// Inorder Traversal
void inorder(struct node *root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%c(%d) ", root->data, root->freq);
        inorder(root->right);
    }
}

// Preorder Traversal
void preorder(struct node *root) {
    if(root != NULL) {
        printf("%c(%d) ", root->data, root->freq);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder Traversal
void postorder(struct node *root) {
    if(root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c(%d) ", root->data, root->freq);
    }
}

// Free allocated memory
void freeTree(struct node *root) {
    if(root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Main Function
int main() {

    int n;
    char ch[MAX];
    int freq[MAX];

    char code[MAX];
    char message[SIZE];
    char encoded[SIZE];
    char decoded[SIZE];

    // Initialize code table
    for(int i = 0; i < MAX; i++)
        codes[i][0] = '\0';

    printf("Enter number of characters: ");
    scanf("%d", &n);

    if(n < 1 || n > MAX) {
        printf("Invalid number of characters");
        return 1;
    }

    printf("\nEnter characters and frequencies:\n");

    for(int i = 0; i < n; i++) {

        scanf(" %c %d", &ch[i], &freq[i]);

        if(freq[i] <= 0) {
            printf("Invalid frequency");
            return 1;
        }

        for(int j = 0; j < i; j++) {
            if(ch[i] == ch[j]) {
                printf("Duplicate character");
                return 1;
            }
        }
    }

    // Construct Huffman Tree
    struct node *root = buildHuffman(ch, freq, n);

    // Generate codes
    generateCodes(root, code, 0);

    // Display codes
    displayCodes(ch, freq, n);

    // Display traversals
    printf("\nInorder: ");
    inorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    // Input message
    printf("\n\nEnter message to encode: ");
    scanf("%9999s", message);

    // Encode
    if(!encode(message, encoded)) {
        printf("Encoding failed. Check characters or message size.\n");
        freeTree(root);
        return 1;
    }

    printf("\nEncoded Message: %s\n", encoded);

    // Decode
    if(decode(root, encoded, decoded))
        printf("Decoded Message: %s\n", decoded);
    else
        printf("Decoding failed.\n");

    // Free memory
    freeTree(root);

    return 0;
}