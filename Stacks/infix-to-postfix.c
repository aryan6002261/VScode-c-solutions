#include <stdio.h>
#include <ctype.h>
#define MAX 100

struct Stack {
    char arr[MAX];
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

int push(struct Stack *s, char val) {
    if (isFull(s)) return 0;

    s->arr[++s->top] = val;
    return 1;
}

int pop(struct Stack *s, char *value) {
    if (isEmpty(s)) return 0;

    *value = s->arr[s->top--];
    return 1;
}

int peek(const struct Stack *s, char *value) {
    if (isEmpty(s)) return 0;

    *value = s->arr[s->top];
    return 1;
}

// Check operator
int isOperator(char ch) {
    return ch=='+' || ch=='-' || ch=='*' ||
           ch=='/' || ch=='^';
}

// Operator precedence
int precedence(char ch) {
    if (ch=='^') return 3;
    if (ch=='*' || ch=='/') return 2;
    if (ch=='+' || ch=='-') return 1;

    return 0;
}

// Infix to Postfix
void infixToPostfix(char infix[], char postfix[]) {
    struct Stack s;
    char ch, top;
    int j = 0;

    initStack(&s);

    for (int i=0; infix[i]!='\0'; i++) {
        ch = infix[i];

        if (isspace(ch)) continue;

        // Operand
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }

        // Opening bracket
        else if (ch=='(') {
            push(&s, ch);
        }

        // Closing bracket
        else if (ch==')') {
            while (!isEmpty(&s)) {
                peek(&s, &top);

                if (top=='(') break;

                pop(&s, &top);
                postfix[j++] = top;
            }

            if (!isEmpty(&s)) pop(&s, &top);
        }

        // Operator
        else if (isOperator(ch)) {
            while (!isEmpty(&s)) {
                peek(&s, &top);

                if (top=='(') break;

                if (precedence(top)>precedence(ch) ||
                   (precedence(top)==precedence(ch) && ch!='^')) {
                    pop(&s, &top);
                    postfix[j++] = top;
                }
                else {
                    break;
                }
            }

            push(&s, ch);
        }
    }

    // Pop remaining operators
    while (!isEmpty(&s)) {
        pop(&s, &top);
        postfix[j++] = top;
    }

    postfix[j] = '\0';
}

int main(void) {
    char infix[MAX], postfix[MAX];

    printf("Enter Infix Expression:\n");
    fgets(infix, MAX, stdin);

    infixToPostfix(infix, postfix);

    printf("\nPostfix Expression:\n%s\n", postfix);

    return 0;
}