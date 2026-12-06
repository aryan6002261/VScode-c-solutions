#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;
    struct Book *next;
};

// Add a book
void insert(struct Book **headRef, int id,
            char title[], char author[]) {

    struct Book *ptr = *headRef;

    while (ptr != NULL) {
        if (ptr->id == id) {
            printf("Book ID already exists!\n");
            return;
        }
        ptr = ptr->next;
    }

    struct Book *newNode =
        (struct Book *)malloc(sizeof(struct Book));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->id = id;
    snprintf(newNode->title, sizeof(newNode->title), "%s", title);
    snprintf(newNode->author, sizeof(newNode->author), "%s", author);
    newNode->issued = 0;
    newNode->next = NULL;

    if (*headRef == NULL) {
        *headRef = newNode;
    }
    else {
        ptr = *headRef;

        while (ptr->next != NULL) {
            ptr = ptr->next;
        }

        ptr->next = newNode;
    }

    printf("Book added successfully!\n");
}

// Search a book
struct Book* search(struct Book *head, int id) {
    while (head != NULL) {
        if (head->id == id) {
            return head;
        }

        head = head->next;
    }

    return NULL;
}

// Delete a book
void delete(struct Book **headRef, int id) {
    struct Book *ptr = *headRef;
    struct Book *prev = NULL;

    while (ptr != NULL && ptr->id != id) {
        prev = ptr;
        ptr = ptr->next;
    }

    if (ptr == NULL) {
        printf("Book not found!\n");
        return;
    }

    if (ptr->issued) {
        printf("Cannot delete an issued book!\n");
        return;
    }

    if (prev == NULL) {
        *headRef = ptr->next;
    }
    else {
        prev->next = ptr->next;
    }

    free(ptr);
    printf("Book deleted successfully!\n");
}

// Issue a book
void issue(struct Book *head, int id) {
    struct Book *ptr = search(head, id);

    if (ptr == NULL) {
        printf("Book not found!\n");
    }
    else if (ptr->issued) {
        printf("Book is already issued!\n");
    }
    else {
        ptr->issued = 1;
        printf("Book issued successfully!\n");
    }
}

// Return a book
void returnBook(struct Book *head, int id) {
    struct Book *ptr = search(head, id);

    if (ptr == NULL) {
        printf("Book not found!\n");
    }
    else if (!ptr->issued) {
        printf("Book is not issued!\n");
    }
    else {
        ptr->issued = 0;
        printf("Book returned successfully!\n");
    }
}

// Display all books
void display(struct Book *head) {
    if (head == NULL) {
        printf("No books available!\n");
        return;
    }

    while (head != NULL) {
        printf("\nBook ID: %d", head->id);
        printf("\nTitle: %s", head->title);
        printf("\nAuthor: %s", head->author);

        if (head->issued) {
            printf("\nStatus: Issued\n");
        }
        else {
            printf("\nStatus: Available\n");
        }

        head = head->next;
    }
}

// Free allocated memory
void freeList(struct Book *head) {
    struct Book *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    struct Book *head = NULL;
    struct Book *found;

    int choice, id;
    char title[50], author[50];

    do {
        printf("\n\n--- LIBRARY MANAGEMENT ---");
        printf("\n1. Add Book");
        printf("\n2. Search Book");
        printf("\n3. Delete Book");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Display Books");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter Book ID: ");
                scanf("%d", &id);

                printf("Enter Book Title: ");
                scanf(" %49[^\n]", title);

                printf("Enter Author Name: ");
                scanf(" %49[^\n]", author);

                insert(&head, id, title, author);
                break;

            case 2:
                printf("Enter Book ID to search: ");
                scanf("%d", &id);

                found = search(head, id);

                if (found != NULL) {
                    printf("\nBook Found!");
                    printf("\nTitle: %s", found->title);
                    printf("\nAuthor: %s", found->author);
                    printf("\nStatus: %s",
                           found->issued ? "Issued" : "Available");
                }
                else {
                    printf("Book not found!\n");
                }
                break;

            case 3:
                printf("Enter Book ID to delete: ");
                scanf("%d", &id);

                delete(&head, id);
                break;

            case 4:
                printf("Enter Book ID to issue: ");
                scanf("%d", &id);

                issue(head, id);
                break;

            case 5:
                printf("Enter Book ID to return: ");
                scanf("%d", &id);

                returnBook(head, id);
                break;

            case 6:
                display(head);
                break;

            case 7:
                freeList(head);
                printf("Exiting Library System...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}