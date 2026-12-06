#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Deque {
    struct Node *front;
    struct Node *rear;
};

void initDeque(struct Deque *q) {
    q->front = NULL;
    q->rear = NULL;
}

int isEmpty(const struct Deque *q) {
    return q->front == NULL;
}

// Insert at front
int insertFront(struct Deque *q, int value) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = q->front;

    if (isEmpty(q)) {
        q->rear = newNode;
    }
    else {
        q->front->prev = newNode;
    }

    q->front = newNode;
    return 1;
}

// Insert at rear
int insertRear(struct Deque *q, int value) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = q->rear;

    if (isEmpty(q)) {
        q->front = newNode;
    }
    else {
        q->rear->next = newNode;
    }

    q->rear = newNode;
    return 1;
}

// Delete from front
int deleteFront(struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque Underflow\n");
        return 0;
    }

    struct Node *temp = q->front;

    *value = temp->data;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }
    else {
        q->front->prev = NULL;
    }

    free(temp);
    return 1;
}

// Delete from rear
int deleteRear(struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque Underflow\n");
        return 0;
    }

    struct Node *temp = q->rear;

    *value = temp->data;
    q->rear = q->rear->prev;

    if (q->rear == NULL) {
        q->front = NULL;
    }
    else {
        q->rear->next = NULL;
    }

    free(temp);
    return 1;
}

// Get front element
int getFront(const struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return 0;
    }

    *value = q->front->data;
    return 1;
}

// Get rear element
int getRear(const struct Deque *q, int *value) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return 0;
    }

    *value = q->rear->data;
    return 1;
}

// Display deque
void display(const struct Deque *q) {
    if (isEmpty(q)) {
        printf("Deque is empty\n");
        return;
    }

    struct Node *ptr = q->front;

    while (ptr != NULL) {
        printf("%d ", ptr->data);
        ptr = ptr->next;
    }

    printf("\n");
}

// Free deque
void freeDeque(struct Deque *q) {
    int value;

    while (deleteFront(q, &value));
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

    freeDeque(&q);

    return 0;
}