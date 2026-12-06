#include <stdio.h>

void insert(int arr[], int *n, int key) {
    int i = *n;

    arr[i] = key;
    (*n)++;

    while(i > 0 && arr[(i-1)/2] < arr[i]) {
        int temp = arr[i];
        arr[i] = arr[(i-1)/2];
        arr[(i-1)/2] = temp;

        i = (i-1)/2;
    }
}

int main() {
    int arr[100] = {50, 30, 40, 10, 20};
    int n = 5;

    int key;

    printf("Enter element: ");
    scanf("%d", &key);

    insert(arr, &n, key);

    printf("Max Heap: ");

    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}