#include <stdio.h>
#define MAX 50

struct PriorityQueue {
    int arr[MAX];
    int priority[MAX];
    int rear;
};

void initQueue(struct PriorityQueue *q) {
    q->rear = -1;
}

int isEmpty(const struct PriorityQueue *q) {
    return q->rear == -1;
}

int isFull(const struct PriorityQueue *q) {
    return q->rear == MAX-1;
}

// Enqueue an element
int enqueue(struct PriorityQueue *q, int value, int priority) {
    if (isFull(q)) {
        printf("Priority Queue Overflow\n");
        return 0;
    }

    q->arr[++q->rear] = value;
    q->priority[q->rear] = priority;

    return 1;
}

// Find highest priority index
int highestPriority(const struct PriorityQueue *q) {
    int index = 0;

    for (int i=1; i<=q->rear; i++) {
        if (q->priority[i] < q->priority[index]) {
            index = i;
        }
    }

    return index;
}

// Dequeue highest priority element
int dequeue(struct PriorityQueue *q, int *value) {
    if (isEmpty(q)) {
        printf("Priority Queue Underflow\n");
        return 0;
    }

    int index = highestPriority(q);

    *value = q->arr[index];

    // Shift remaining elements
    for (int i=index; i<q->rear; i++) {
        q->arr[i] = q->arr[i+1];
        q->priority[i] = q->priority[i+1];
    }

    q->rear--;

    return 1;
}

// Peek highest priority element
int peek(const struct PriorityQueue *q, int *value) {
    if (isEmpty(q)) {
        printf("Priority Queue is empty\n");
        return 0;
    }

    int index = highestPriority(q);

    *value = q->arr[index];
    return 1;
}

// Display priority queue
void display(const struct PriorityQueue *q) {
    if (isEmpty(q)) {
        printf("Priority Queue is empty\n");
        return;
    }

    for (int i=0; i<=q->rear; i++) {
        printf("[%d, P%d] ", q->arr[i], q->priority[i]);
    }

    printf("\n");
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

    return 0;
}