#include <stdio.h>

void heapify(int arr[], int n, int i) {
    int smallest = i;

    int left = 2*i + 1;
    int right = 2*i + 2;

    if(left < n && arr[left] < arr[smallest])
        smallest = left;

    if(right < n && arr[right] < arr[smallest])
        smallest = right;

    if(smallest != i) {
        int temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;

        heapify(arr, n, smallest);
    }
}

int main() {
    int arr[] = {30, 10, 20, 5, 15};
    int n = 5;

    heapify(arr, n, 0);

    printf("Min Heap: ");

    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}