#include <stdio.h>

long long power(int base, int exp) {
    if (exp == 0) return 1;

    return base * power(base, exp-1);
}

int main(void) {
    int base, exp;

    printf("Enter base and exponent: ");
    scanf("%d%d", &base, &exp);

    if (exp < 0) {
        printf("Negative exponent not supported!\n");
        return 0;
    }

    printf("Result = %lld\n", power(base, exp));

    return 0;
}