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

void deleteRoot(int arr[], int *n) {
    if(*n <= 0)
        return;

    arr[0] = arr[*n - 1];
    (*n)--;

    heapify(arr, *n, 0);
}

int main() {
    int arr[] = {5, 10, 20, 30, 40};
    int n = 5;

    deleteRoot(arr, &n);

    printf("After Deletion: ");

    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}