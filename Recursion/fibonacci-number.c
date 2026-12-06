#include <stdio.h>

int fibonacci(int n) {
    if (n <= 1) return n;

    return fibonacci(n-1) + fibonacci(n-2);
}

int main(void) {
    int n;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    if (n < 0 || n > 46) {
        printf("Enter between 0 and 46 terms!\n");
        return 0;
    }

    printf("Fibonacci Series:\n");

    for (int i=0; i<n; i++) {
        printf("%d ", fibonacci(i));
    }

    printf("\n");

    return 0;
}