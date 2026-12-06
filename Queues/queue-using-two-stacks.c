#include <stdio.h>
#define MAX 50

struct Stack {
    int arr[MAX];
    int top;
};

struct Queue {
    struct Stack s1;
    struct Stack s2;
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

int push(struct Stack *s, int value) {
    if (isFull(s)) return 0;

    s->arr[++s->top] = value;
    return 1;
}

int pop(struct Stack *s, int *value) {
    if (isEmpty(s)) return 0;

    *value = s->arr[s->top--];
    return 1;
}

void initQueue(struct Queue *q) {
    initStack(&q->s1);
    initStack(&q->s2);
}

int isEmptyQueue(const struct Queue *q) {
    return isEmpty(&q->s1) && isEmpty(&q->s2);
}

// Enqueue
int enqueue(struct Queue *q, int value) {
    if (q->s1.top + q->s2.top + 2 >= MAX) {
        printf("Queue Overflow\n");
        return 0;
    }

    return push(&q->s1, value);
}

// Transfer elements
void transfer(struct Queue *q) {
    int value;

    while (!isEmpty(&q->s1)) {
        pop(&q->s1, &value);
        push(&q->s2, value);
    }
}

// Dequeue
int dequeue(struct Queue *q, int *value) {
    if (isEmptyQueue(q)) {
        printf("Queue Underflow\n");
        return 0;
    }

    if (isEmpty(&q->s2)) {
        transfer(q);
    }

    return pop(&q->s2, value);
}

// Peek front element
int peek(const struct Queue *q, int *value) {
    if (isEmptyQueue(q)) {
        printf("Queue is empty\n");
        return 0;
    }

    if (!isEmpty(&q->s2)) {
        *value = q->s2.arr[q->s2.top];
    }
    else {
        *value = q->s1.arr[0];
    }

    return 1;
}

// Display queue
void display(const struct Queue *q) {
    if (isEmptyQueue(q)) {
        printf("Queue is empty\n");
        return;
    }

    // Display s2 from top to bottom
    for (int i=q->s2.top; i>=0; i--) {
        printf("%d ", q->s2.arr[i]);
    }

    // Display s1 from bottom to top
    for (int i=0; i<=q->s1.top; i++) {
        printf("%d ", q->s1.arr[i]);
    }

    printf("\n");
}

int main(void) {
    struct Queue q;
    int value;

    initQueue(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);

    printf("After enqueue:\n");
    display(&q);

    dequeue(&q, &value);
    dequeue(&q, &value);

    printf("\nAfter dequeue:\n");
    display(&q);

    if (peek(&q, &value)) {
        printf("\nFront element: %d\n", value);
    }

    return 0;
}