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

// Create a cycle at a given position (0-based)
void createCycle(struct Node *head, int position) {
    if (head == NULL || position < 0) return;

    struct Node *target = head;
    struct Node *last = head;

    for (int i = 0; i < position && target != NULL; i++) {
        target = target->next;
    }

    if (target == NULL) return;

    while (last->next != NULL) {
        last = last->next;
    }

    last->next = target;
}

// Detect cycle and return its starting node
struct Node* detectCycle(struct Node *head) {
    struct Node *slow = head;
    struct Node *fast = head;

    // PHASE 1: Detect cycle
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {

            // PHASE 2: Find cycle starting node
            slow = head;

            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }

            return slow;
        }
    }

    return NULL;
}

// Remove cycle to restore normal linked list
void removeCycle(struct Node *cycleStart) {
    if (cycleStart == NULL) return;

    struct Node *last = cycleStart;

    while (last->next != cycleStart) {
        last = last->next;
    }

    last->next = NULL;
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
    struct Node *cycleStart;

    insertLast(&head, 1);
    insertLast(&head, 2);
    insertLast(&head, 3);
    insertLast(&head, 4);
    insertLast(&head, 5);

    // Create cycle at position 2 (node containing 3)
    createCycle(head, 2);

    // CYCLE DETECTION
    cycleStart = detectCycle(head);

    if (cycleStart != NULL) {
        printf("Cycle detected!\n");
        printf("Cycle starts at node: %d\n", cycleStart->data);

        removeCycle(cycleStart);
    }
    else {
        printf("No cycle detected!\n");
    }

    printf("\nLinked List after removing cycle:\n");
    display(head);

    freeList(head);

    return 0;
}