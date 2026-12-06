#include <stdio.h>
#define MAX 50

struct Stack {
    int arr[MAX];
    int top;
};

void initStack(struct Stack *s) {
    s->top = -1;
}

int isEmpty(const struct Stack *s) {
    return s->top == -1;
}

int isFull(const struct Stack *s) {
    return s->top == MAX-1;
}

int push(struct Stack *s, int val) {
    if (isFull(s)) return 0;

    s->arr[++s->top] = val;
    return 1;
}

int pop(struct Stack *s, int *value) {
    if (isEmpty(s)) return 0;

    *value = s->arr[s->top--];
    return 1;
}

void display(const struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }

    for (int i=s->top; i>=0; i--) {
        printf("%d\n", s->arr[i]);
    }
}

// Insert element at bottom
void insertAtBottom(struct Stack *s, int val) {
    int temp;

    if (isEmpty(s)) {
        push(s, val);
        return;
    }

    pop(s, &temp);

    insertAtBottom(s, val);

    push(s, temp);
}

// Reverse stack
void reverse(struct Stack *s) {
    int temp;

    if (isEmpty(s)) return;

    pop(s, &temp);

    reverse(s);

    insertAtBottom(s, temp);
}

int main(void) {
    struct Stack s;

    initStack(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    push(&s, 40);

    printf("Original Stack:\n");
    display(&s);

    reverse(&s);

    printf("\nReversed Stack:\n");
    display(&s);

    return 0;
}