#include <stdio.h>
#include <stdlib.h>

struct Node {
    int coeff;
    int exp;
    struct Node *next;
};

// Insert a term at the end
void insertLast(struct Node **headRef, int coeff, int exp) {
    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->coeff = coeff;
    newNode->exp = exp;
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

// Read a polynomial
void readPolynomial(struct Node **headRef) {
    int n, coeff, exp;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    for (int i=0; i<n; i++) {
        printf("Enter coefficient and exponent: ");
        scanf("%d%d", &coeff, &exp);

        insertLast(headRef, coeff, exp);
    }
}

// Add two polynomials
struct Node* addPolynomial(struct Node *p1, struct Node *p2) {
    struct Node *result = NULL;

    while (p1 != NULL && p2 != NULL) {

        if (p1->exp == p2->exp) {
            int sum = p1->coeff + p2->coeff;

            if (sum != 0) {
                insertLast(&result, sum, p1->exp);
            }

            p1 = p1->next;
            p2 = p2->next;
        }

        else if (p1->exp > p2->exp) {
            insertLast(&result, p1->coeff, p1->exp);
            p1 = p1->next;
        }

        else {
            insertLast(&result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
    }

    while (p1 != NULL) {
        insertLast(&result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        insertLast(&result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

// Display polynomial
void display(struct Node *head) {
    if (head == NULL) {
        printf("0\n");
        return;
    }

    while (head != NULL) {
        printf("%dx^%d", head->coeff, head->exp);

        head = head->next;

        if (head != NULL) {
            printf(" + ");
        }
    }

    printf("\n");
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
    struct Node *p1 = NULL;
    struct Node *p2 = NULL;
    struct Node *result = NULL;

    printf("Enter First Polynomial:\n");
    readPolynomial(&p1);

    printf("\nEnter Second Polynomial:\n");
    readPolynomial(&p2);

    printf("\nFirst Polynomial:\n");
    display(p1);

    printf("\nSecond Polynomial:\n");
    display(p2);

    result = addPolynomial(p1, p2);

    printf("\nResultant Polynomial:\n");
    display(result);

    freeList(p1);
    freeList(p2);
    freeList(result);

    return 0;
}