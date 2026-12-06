#include <stdio.h>

#define K 3
#define N 3

struct Element {
    int value;
    int list;
    int index;
};

struct Element heap[100];
int size = 0;

// Swap
void swap(struct Element *a, struct Element *b) {
    struct Element temp = *a;
    *a = *b;
    *b = temp;
}

// Insert into Min Heap
void insert(struct Element x) {
    int i = size;
    heap[i] = x;
    size++;

    while(i > 0 &&
          heap[(i-1)/2].value > heap[i].value) {

        swap(&heap[i], &heap[(i-1)/2]);
        i = (i-1)/2;
    }
}

// Delete minimum
struct Element extractMin() {
    struct Element min = heap[0];

    heap[0] = heap[size-1];
    size--;

    int i = 0;

    while(1) {
        int smallest = i;
        int left = 2*i+1;
        int right = 2*i+2;

        if(left < size &&
           heap[left].value < heap[smallest].value)
            smallest = left;

        if(right < size &&
           heap[right].value < heap[smallest].value)
            smallest = right;

        if(smallest == i)
            break;

        swap(&heap[i], &heap[smallest]);
        i = smallest;
    }

    return min;
}

int main() {

    int arr[K][N] = {
        {1, 4, 7},
        {2, 5, 8},
        {3, 6, 9}
    };

    // Insert first element of every list
    for(int i = 0; i < K; i++) {
        struct Element x;

        x.value = arr[i][0];
        x.list = i;
        x.index = 0;

        insert(x);
    }

    printf("Merged Sorted List: ");

    while(size > 0) {

        struct Element x = extractMin();

        printf("%d ", x.value);

        int next = x.index + 1;

        // Insert next element from same list
        if(next < N) {
            struct Element newNode;

            newNode.value = arr[x.list][next];
            newNode.list = x.list;
            newNode.index = next;

            insert(newNode);
        }
    }

    return 0;
}