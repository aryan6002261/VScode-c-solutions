#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int priority;
    struct Node *next;
};

struct PriorityQueue {
    struct Node *front;
};

void initQueue(struct PriorityQueue *q) {
    q->front = NULL;
}

int isEmpty(const struct PriorityQueue *q) {
    return q->front == NULL;
}

// Enqueue according to priority
int enqueue(struct PriorityQueue *q, int value, int priority) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    newNode->data = value;
    newNode->priority = priority;

    // Insert at beginning if highest priority
    if (isEmpty(q) || priority < q->front->priority) {
        newNode->next = q->front;
        q->front = newNode;
        return 1;
    }

    struct Node *ptr = q->front;

    // Equal priorities retain FIFO order
    while (ptr->next != NULL &&
           ptr->next->priority <= priority) {
        ptr = ptr->next;
    }

    newNode->next = ptr->next;
    ptr->next = newNode;

    return 1;
}

// Dequeue highest priority element
int dequeue(struct PriorityQueue *q, int *value) {
    if (isEmpty(q)) {
        printf("Priority Queue Underflow\n");
        return 0;
    }

    struct Node *temp = q->front;

    *value = temp->data;
    q->front = q->front->next;

    free(temp);
    return 1;
}

// Peek highest priority element
int peek(const struct PriorityQueue *q, int *value) {
    if (isEmpty(q)) {
        printf("Priority Queue is empty\n");
        return 0;
    }

    *value = q->front->data;
    return 1;
}

// Display priority queue
void display(const struct PriorityQueue *q) {
    if (isEmpty(q)) {
        printf("Priority Queue is empty\n");
        return;
    }

    struct Node *ptr = q->front;

    while (ptr != NULL) {
        printf("[%d, P%d] -> ", ptr->data, ptr->priority);
        ptr = ptr->next;
    }

    printf("NULL\n");
}

// Free memory
void freeQueue(struct PriorityQueue *q) {
    int value;

    while (dequeue(q, &value));
}

int main(void) {
    struct PriorityQueue q;
    int value;

    initQueue(&q);

    enqueue(&q, 10, 3);
    enqueue(&q, 20, 1);
    enqueue(&q, 30, 2);
    enqueue(&q, 40, 1);

    printf("After enqueue:\n");
    display(&q);

    dequeue(&q, &value);

    printf("\nAfter dequeue:\n");
    display(&q);

    if (peek(&q, &value)) {
        printf("\nHighest priority element: %d\n", value);
    }

    freeQueue(&q);

    return 0;
}