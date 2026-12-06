#include <stdio.h>

#define MAX 100

int heap[MAX];
int n = 0;

// Insert into Max Heap
void insert(int key) {
    if(n == MAX) {
        printf("Queue Full\n");
        return;
    }

    int i = n;
    heap[i] = key;
    n++;

    while(i > 0 && heap[(i-1)/2] < heap[i]) {
        int temp = heap[i];
        heap[i] = heap[(i-1)/2];
        heap[(i-1)/2] = temp;

        i = (i-1)/2;
    }
}

// Delete highest priority
int deleteMax() {
    if(n == 0) {
        printf("Queue Empty\n");
        return -1;
    }

    int max = heap[0];

    heap[0] = heap[n-1];
    n--;

    int i = 0;

    while(1) {
        int largest = i;
        int left = 2*i+1;
        int right = 2*i+2;

        if(left < n && heap[left] > heap[largest])
            largest = left;

        if(right < n && heap[right] > heap[largest])
            largest = right;

        if(largest == i)
            break;

        int temp = heap[i];
        heap[i] = heap[largest];
        heap[largest] = temp;

        i = largest;
    }

    return max;
}

// Display
void display() {
    if(n == 0) {
        printf("Queue Empty\n");
        return;
    }

    printf("Priority Queue: ");

    for(int i = 0; i < n; i++)
        printf("%d ", heap[i]);

    printf("\n");
}

int main() {
    int choice, x;

    while(1) {
        printf("\n1.Insert");
        printf("\n2.Delete");
        printf("\n3.Peek");
        printf("\n4.Display");
        printf("\n5.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter priority: ");
                scanf("%d", &x);
                insert(x);
                break;

            case 2:
                x = deleteMax();
                if(x != -1)
                    printf("Deleted: %d\n", x);
                break;

            case 3:
                if(n == 0)
                    printf("Queue Empty\n");
                else
                    printf("Highest Priority: %d\n", heap[0]);
                break;

            case 4:
                display();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
}