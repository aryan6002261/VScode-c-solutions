#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 10

struct Node {
    char word[50];
    char meaning[200];
    struct Node *next;
};

struct Node *table[SIZE];

// Hash function
int hash(char word[]) {
    int sum = 0;

    for (int i=0; word[i]!='\0'; i++) {
        sum += word[i];
    }

    return sum % SIZE;
}

// Insert a word
void insert(char word[], char meaning[]) {
    int index = hash(word);

    struct Node *ptr = table[index];

    // Check for duplicate word
    while (ptr != NULL) {
        if (strcmp(ptr->word, word) == 0) {
            printf("Word already exists!\n");
            return;
        }

        ptr = ptr->next;
    }

    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    strcpy(newNode->word, word);
    strcpy(newNode->meaning, meaning);

    newNode->next = table[index];
    table[index] = newNode;

    printf("Word inserted successfully!\n");
}

// Search a word
void search(char word[]) {
    int index = hash(word);

    struct Node *ptr = table[index];

    while (ptr != NULL) {
        if (strcmp(ptr->word, word) == 0) {
            printf("\nWord: %s", ptr->word);
            printf("\nMeaning: %s\n", ptr->meaning);
            return;
        }

        ptr = ptr->next;
    }

    printf("Word not found!\n");
}

// Delete a word
void delete(char word[]) {
    int index = hash(word);

    struct Node *ptr = table[index];
    struct Node *prev = NULL;

    while (ptr != NULL) {
        if (strcmp(ptr->word, word) == 0) {

            if (prev == NULL) {
                table[index] = ptr->next;
            }
            else {
                prev->next = ptr->next;
            }

            free(ptr);
            printf("Word deleted successfully!\n");
            return;
        }

        prev = ptr;
        ptr = ptr->next;
    }

    printf("Word not found!\n");
}

// Display dictionary
void display() {
    for (int i=0; i<SIZE; i++) {
        printf("\nIndex %d: ", i);

        struct Node *ptr = table[i];

        while (ptr != NULL) {
            printf("[%s : %s] -> ",
                   ptr->word, ptr->meaning);

            ptr = ptr->next;
        }

        printf("NULL");
    }

    printf("\n");
}

// Free allocated memory
void freeTable() {
    for (int i=0; i<SIZE; i++) {
        struct Node *ptr = table[i];

        while (ptr != NULL) {
            struct Node *temp = ptr;
            ptr = ptr->next;
            free(temp);
        }

        table[i] = NULL;
    }
}

int main() {
    int choice;
    char word[50], meaning[200];

    do {
        printf("\n\n--- DICTIONARY USING HASHING ---");
        printf("\n1. Insert Word");
        printf("\n2. Search Word");
        printf("\n3. Delete Word");
        printf("\n4. Display Dictionary");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter Word: ");
                scanf(" %49s", word);

                printf("Enter Meaning: ");
                scanf(" %199[^\n]", meaning);

                insert(word, meaning);
                break;

            case 2:
                printf("Enter Word to search: ");
                scanf(" %49s", word);

                search(word);
                break;

            case 3:
                printf("Enter Word to delete: ");
                scanf(" %49s", word);

                delete(word);
                break;

            case 4:
                display();
                break;

            case 5:
                freeTable();
                printf("Exiting Dictionary...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}