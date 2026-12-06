#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Queue {
    struct Node *rear;
};

void initQueue(struct Queue *q) {
    q->rear = NULL;
}

int isEmpty(const struct Queue *q) {
    return q->rear == NULL;
}

int enqueue(struct Queue *q, int value) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    newNode->data = value;

    if (isEmpty(q)) {
        newNode->next = newNode;
        q->rear = newNode;
    }
    else {
        newNode->next = q->rear->next;
        q->rear->next = newNode;
        q->rear = newNode;
    }

    return 1;
}

int dequeue(struct Queue *q, int *value) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return 0;
    }

    struct Node *front = q->rear->next;

    *value = front->data;

    if (front == q->rear) {
        q->rear = NULL;
    }
    else {
        q->rear->next = front->next;
    }

    free(front);
    return 1;
}

int peek(const struct Queue *q, int *value) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return 0;
    }

    *value = q->rear->next->data;
    return 1;
}

void display(const struct Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }

    struct Node *ptr = q->rear->next;

    do {
        printf("%d ", ptr->data);
        ptr = ptr->next;
    } while (ptr != q->rear->next);

    printf("\n");
}

void freeQueue(struct Queue *q) {
    int value;

    while (dequeue(q, &value));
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

    freeQueue(&q);

    return 0;
}