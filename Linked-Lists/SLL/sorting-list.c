#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

// Insert a node at the end
void insertLast(struct Node **headRef, int newData) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = newData;
    newNode->next = NULL;

    if (*headRef == NULL) {
        *headRef = newNode;
        return;
    }

    struct Node *last = *headRef;

    while (last->next != NULL) {
        last = last->next;
    }

    last->next = newNode;
}

// Sort linked list using Bubble Sort
void sort(struct Node *head) {
    if (head == NULL) return;

    int swapped;
    struct Node *ptr;
    struct Node *last = NULL;

    do {
        swapped = 0;
        ptr = head;

        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;

                swapped = 1;
            }

            ptr = ptr->next;
        }

        last = ptr;

    } while (swapped);
}

// Display the linked list
void display(struct Node *head) {
    if (head == NULL) {
        printf("NULL\n");
        return;
    }

    printf("%d -> ", head->data);
    display(head->next);
}

// Free allocated memory
void freeList(struct Node *head) {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    struct Node *head = NULL;

    insertLast(&head, 5);
    insertLast(&head, 2);
    insertLast(&head, 8);
    insertLast(&head, 1);
    insertLast(&head, 4);

    printf("Original Linked List:\n");
    display(head);

    sort(head);

    printf("\nSorted Linked List:\n");
    display(head);

    freeList(head);

    return 0;
}