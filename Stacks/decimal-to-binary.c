#include <stdio.h>
#define MAX 50

struct Stack {
    int arr[MAX];
    int top;
};

void initStack(struct Stack *s) {
    s->top = -1;
}

int isEmpty(const struct Stack *s) {
    return s->top == -1;
}

int isFull(const struct Stack *s) {
    return s->top == MAX-1;
}

int push(struct Stack *s, int val) {
    if (isFull(s)) return 0;

    s->arr[++s->top] = val;
    return 1;
}

int pop(struct Stack *s, int *value) {
    if (isEmpty(s)) return 0;

    *value = s->arr[s->top--];
    return 1;
}

// Decimal to Binary
void decimalToBinary(int num) {
    struct Stack s;
    int rem;

    initStack(&s);

    if (num==0) {
        printf("Binary = 0\n");
        return;
    }

    while (num>0) {
        rem = num%2;
        push(&s, rem);
        num /= 2;
    }

    printf("Binary = ");

    while (!isEmpty(&s)) {
        pop(&s, &rem);
        printf("%d", rem);
    }

    printf("\n");
}

int main(void) {
    int num;

    printf("Enter Decimal Number:\n");
    scanf("%d", &num);

    if (num<0) {
        printf("Enter a non-negative number!\n");
        return 0;
    }

    decimalToBinary(num);

    return 0;
}