#include <stdio.h>

int main() {
    int heap[100] = {90, 50, 70, 20, 30};
    int n = 5;

    printf("Heap Elements: ");

    for(int i = 0; i < n; i++) {
        printf("%d ", heap[i]);
    }

    return 0;
}