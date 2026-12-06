#include <stdio.h>

long long reverse(int n, long long rev) {
    if (n == 0) return rev;

    return reverse(n/10, rev*10 + n%10);
}

int isPalindrome(int n) {
    return n == reverse(n, 0);
}

int main(void) {
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Enter a non-negative number!\n");
        return 0;
    }

    if (isPalindrome(n)) {
        printf("Palindrome Number\n");
    }
    else {
        printf("Not a Palindrome Number\n");
    }

    return 0;
}