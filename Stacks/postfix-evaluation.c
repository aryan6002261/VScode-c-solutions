#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX 100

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

// Evaluate Postfix Expression
int evaluate(char postfix[], int *result) {
    struct Stack s;
    int a, b, val;

    initStack(&s);

    for (int i=0; postfix[i]!='\0'; i++) {
        char ch = postfix[i];

        if (isspace(ch)) continue;

        // Operand
        if (isdigit(ch)) {
            if (!push(&s, ch-'0')) return 0;
        }

        // Operator
        else {
            if (!pop(&s, &b) || !pop(&s, &a)) {
                return 0;
            }

            switch (ch) {
                case '+':
                    val = a+b;
                    break;

                case '-':
                    val = a-b;
                    break;

                case '*':
                    val = a*b;
                    break;

                case '/':
                    if (b==0) return 0;
                    val = a/b;
                    break;

                case '^':
                    if (b<0) return 0;

                    val = 1;
                    for (int j=0; j<b; j++) {
                        val *= a;
                    }
                    break;

                default:
                    return 0;
            }

            if (!push(&s, val)) return 0;
        }
    }

    if (s.top != 0) return 0;

    return pop(&s, result);
}

int main(void) {
    char postfix[MAX];
    int result;

    printf("Enter Postfix Expression:\n");
    fgets(postfix, MAX, stdin);

    if (evaluate(postfix, &result)) {
        printf("\nResult = %d\n", result);
    }
    else {
        printf("\nInvalid Expression!\n");
    }

    return 0;
}