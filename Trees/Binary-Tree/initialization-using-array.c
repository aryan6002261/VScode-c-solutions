#include <stdio.h>

int main() {
    int tree[100] = {1, 2, 3, 4, 5};
    int n = 5;

    printf("Binary Tree Elements:\n");

    for(int i = 0; i < n; i++) {
        printf("%d ", tree[i]);
    }

    return 0;
}