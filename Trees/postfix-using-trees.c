#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX 100

char stack[MAX];
int top = -1;

int evalStack[MAX];
int etop = -1;

// Push character
void push(char x) {
    stack[++top] = x;
}

// Pop character
char pop() {
    return stack[top--];
}

// Operator precedence
int precedence(char x) {
    if(x == '^')
        return 3;

    if(x == '*' || x == '/')
        return 2;

    if(x == '+' || x == '-')
        return 1;

    return 0;
}

// Infix to Postfix
void infixToPostfix(char infix[], char postfix[]) {

    int j = 0;

    for(int i = 0; infix[i] != '\0'; i++) {

        char x = infix[i];

        // Operand
        if(isdigit((unsigned char)x)) {
            postfix[j++] = x;
        }

        // Opening bracket
        else if(x == '(') {
            push(x);
        }

        // Closing bracket
        else if(x == ')') {

            while(top != -1 && stack[top] != '(')
                postfix[j++] = pop();

            if(top != -1)
                pop();
        }

        // Operator
        else {
            while(top != -1 && stack[top] != '(' &&
                 (precedence(stack[top]) > precedence(x) ||
                 (precedence(stack[top]) == precedence(x)
                  && x != '^'))) {

                postfix[j++] = pop();
            }

            push(x);
        }
    }

    // Pop remaining operators
    while(top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}

// Stack push for evaluation
void pushEval(int x) {
    evalStack[++etop] = x;
}

// Stack pop for evaluation
int popEval() {
    return evalStack[etop--];
}

// Evaluate Postfix
int evaluate(char postfix[]) {

    etop = -1;

    for(int i = 0; postfix[i] != '\0'; i++) {

        char x = postfix[i];

        if(isdigit((unsigned char)x)) {
            pushEval(x - '0');
        }

        else {
            int b = popEval();
            int a = popEval();
            int result;

            switch(x) {

                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if(b == 0) {
                        printf("Division by zero\n");
                        return 0;
                    }
                    result = a / b;
                    break;

                case '^':
                    result = (int)pow(a, b);
                    break;

                default:
                    return 0;
            }

            pushEval(result);
        }
    }

    return popEval();
}

int main() {

    char infix[MAX];
    char postfix[MAX];

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    top = -1;

    infixToPostfix(infix, postfix);

    printf("\nPostfix Expression: %s", postfix);

    printf("\nEvaluated Result: %d", evaluate(postfix));

    return 0;
}