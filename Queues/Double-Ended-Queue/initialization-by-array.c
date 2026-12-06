#include <stdio.h>
#define MAX 50

struct Deque {
    int arr[MAX];
    int front;
    int rear;
};

void initDeque(struct Deque *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(const struct Deque *q) {
    return q->front == -1;
}

int isFull(const struct Deque *q) {
    return (q->rear + 1) % MAX == q->front;
}

// Insert at front
int insertFront(struct Deque *q, int value) {
    if (isFull(q)) {
        printf("Deque Overflow\n");
        return 0;
    }

    if (isEmpty(q)) {
        q->front = q->rear = 0;
    }
    else {
        q->front = (q->front - 1 + MAX) % MAX;
    }

    q->arr[q->front] = value;
    return 1;
}

// Insert at rear
int insertRear(struct Deque *q, int value) {
    if (isFull(q)) {
        printf("Deque Overflow\n");
        return 0;
    }

    if (isEmpty(q)) {
        q->front = q->rear = 0;
    }
    else {
        q->rear = (q->rear + 1) % MAX;
    }

    q->arr[q->rear] = value;
    return 1;
}

// Delete from front
int deleteFront(struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque Underflow\n");
        return 0;
    }

    *value = q->arr[q->front];

    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }
    else {
        q->front = (q->front + 1) % MAX;
    }

    return 1;
}

// Delete from rear
int deleteRear(struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque Underflow\n");
        return 0;
    }

    *value = q->arr[q->rear];

    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }
    else {
        q->rear = (q->rear - 1 + MAX) % MAX;
    }

    return 1;
}

// Get front element
int getFront(const struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return 0;
    }

    *value = q->arr[q->front];
    return 1;
}

// Get rear element
int getRear(const struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return 0;
    }

    *value = q->arr[q->rear];
    return 1;
}

// Display deque
void display(const struct Deque *q) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return;
    }

    int i = q->front;

    while (1) {
        printf("%d ", q->arr[i]);

        if (i == q->rear) break;

        i = (i + 1) % MAX;
    }

    printf("\n");
}

int main(void) {
    struct Deque q;
    int value;

    initDeque(&q);

    insertRear(&q, 10);
    insertRear(&q, 20);
    insertFront(&q, 5);
    insertFront(&q, 1);

    printf("After insertion:\n");
    display(&q);

    deleteFront(&q, &value);
    deleteRear(&q, &value);

    printf("\nAfter deletion:\n");
    display(&q);

    if (getFront(&q, &value)) {
        printf("\nFront element: %d\n", value);
    }

    if (getRear(&q, &value)) {
        printf("Rear element: %d\n", value);
    }

    return 0;
}