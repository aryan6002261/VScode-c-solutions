#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Stack {
    struct Node *top;
};

// Initialize stack
void initStack(struct Stack *s) {
    s->top = NULL;
}

// Check if stack is empty
int isEmpty(const struct Stack *s) {
    return s->top == NULL;
}

// Push an element
int push(struct Stack *s, int val) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    newNode->data = val;
    newNode->next = s->top;
    s->top = newNode;

    return 1;
}

// Pop an element
int pop(struct Stack *s, int *value) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        return 0;
    }

    struct Node *temp = s->top;

    *value = temp->data;
    s->top = s->top->next;

    free(temp);
    return 1;
}

// Peek top element
int peek(const struct Stack *s, int *value) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return 0;
    }

    *value = s->top->data;
    return 1;
}

// Display stack
void display(const struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }

    struct Node *ptr = s->top;

    while (ptr != NULL) {
        printf("%d\n", ptr->data);
        ptr = ptr->next;
    }
}

// Free stack memory
void freeStack(struct Stack *s) {
    int value;

    while (pop(s, &value));
}

int main(void) {
    struct Stack s;
    int value;

    initStack(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    push(&s, 40);

    printf("After pushing values:\n");
    display(&s);

    pop(&s, &value);
    pop(&s, &value);

    printf("\nAfter popping values:\n");
    display(&s);

    if (peek(&s, &value)) {
        printf("\nTop element: %d\n", value);
    }

    freeStack(&s);

    return 0;
}