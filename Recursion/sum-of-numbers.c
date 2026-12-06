#include <stdio.h>

long long sum(int n) {
    if (n == 0) return 0;

    return n + sum(n-1);
}

int main(void) {
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 0 || n > 65535) {
        printf("Invalid input!\n");
        return 0;
    }

    printf("Sum = %lld\n", sum(n));

    return 0;
}