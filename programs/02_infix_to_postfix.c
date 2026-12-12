#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX 256

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) {
        stack[++top] = ch;
    }
}

char pop(void) {
    if (top >= 0) {
        return stack[top--];
    }
    return '\0';
}

char peek(void) {
    if (top >= 0) {
        return stack[top];
    }
    return '\0';
}

int precedence(char op) {
    if (op == '*' || op == '/') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

int is_operator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

void infix_to_postfix(const char *infix, char *postfix) {
    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace((unsigned char)ch)) {
            continue;
        } else if (isalnum((unsigned char)ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (top != -1 && peek() != '(') {
                postfix[j++] = pop();
            }
            if (peek() == '(') {
                pop();
            }
        } else if (is_operator(ch)) {
            while (top != -1 && peek() != '(' && precedence(peek()) >= precedence(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }

    while (top != -1) {
        if (peek() != '(') {
            postfix[j++] = pop();
        } else {
            pop();
        }
    }

    postfix[j] = '\0';
}

int main(void) {
    char infix[MAX];
    char postfix[MAX];

    printf("Enter a valid parenthesized infix expression: ");
    if (fgets(infix, sizeof(infix), stdin) == NULL) {
        return 1;
    }
    infix[strcspn(infix, "\n")] = '\0';

    infix_to_postfix(infix, postfix);
    printf("Postfix expression: %s\n", postfix);

    return 0;
}
