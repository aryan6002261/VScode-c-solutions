#include <stdio.h>

int sumDigits(int n) {
    if (n == 0) return 0;

    return n%10 + sumDigits(n/10);
}

int main(void) {
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Enter a non-negative number!\n");
        return 0;
    }

    printf("Sum of digits = %d\n", sumDigits(n));

    return 0;
}