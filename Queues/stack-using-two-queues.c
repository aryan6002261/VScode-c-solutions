#include <stdio.h>
#define MAX 50

struct Queue {
    int arr[MAX];
    int front;
    int rear;
};

struct Stack {
    struct Queue q1;
    struct Queue q2;
};

void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(const struct Queue *q) {
    return q->front == -1;
}

int isFull(const struct Queue *q) {
    return q->rear == MAX-1;
}

int enqueue(struct Queue *q, int value) {
    if (isFull(q)) return 0;

    if (isEmpty(q)) {
        q->front = 0;
    }

    q->arr[++q->rear] = value;
    return 1;
}

int dequeue(struct Queue *q, int *value) {
    if (isEmpty(q)) return 0;

    *value = q->arr[q->front++];

    if (q->front > q->rear) {
        q->front = -1;
        q->rear = -1;
    }

    return 1;
}

void initStack(struct Stack *s) {
    initQueue(&s->q1);
    initQueue(&s->q2);
}

int isEmptyStack(const struct Stack *s) {
    return isEmpty(&s->q1);
}

// Push
int push(struct Stack *s, int value) {
    if (s->q1.rear - s->q1.front + 1 >= MAX) {
        printf("Stack Overflow\n");
        return 0;
    }

    // Insert new element into q2
    if (!enqueue(&s->q2, value)) {
        return 0;
    }

    // Move all q1 elements into q2
    int temp;

    while (!isEmpty(&s->q1)) {
        dequeue(&s->q1, &temp);
        enqueue(&s->q2, temp);
    }

    // Swap q1 and q2
    struct Queue tempQueue = s->q1;
    s->q1 = s->q2;
    s->q2 = tempQueue;

    return 1;
}

// Pop
int pop(struct Stack *s, int *value) {
    if (isEmptyStack(s)) {
        printf("Stack Underflow\n");
        return 0;
    }

    return dequeue(&s->q1, value);
}

// Peek
int peek(const struct Stack *s, int *value) {
    if (isEmptyStack(s)) {
        printf("Stack is empty\n");
        return 0;
    }

    *value = s->q1.arr[s->q1.front];
    return 1;
}

// Display stack
void display(const struct Stack *s) {
    if (isEmptyStack(s)) {
        printf("Stack is empty\n");
        return;
    }

    for (int i=s->q1.front; i<=s->q1.rear; i++) {
        printf("%d\n", s->q1.arr[i]);
    }
}

int main(void) {
    struct Stack s;
    int value;

    initStack(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    push(&s, 40);

    printf("After pushing:\n");
    display(&s);

    pop(&s, &value);
    pop(&s, &value);

    printf("\nAfter popping:\n");
    display(&s);

    if (peek(&s, &value)) {
        printf("\nTop element: %d\n", value);
    }

    return 0;
}