#include <iostream>
#include <cstring>
using namespace std;

char stack[100];
int top = -1;

// Push element into stack
void push(char x) {
    stack[++top] = x;
}

// Pop element from stack
char pop() {
    return stack[top--];
}

// Check operator precedence
int priority(char x) {
    if (x == '^')
        return 3;
    else if (x == '*' || x == '/' || x == '%')
        return 2;
    else if (x == '+' || x == '-')
        return 1;
    else
        return 0;
}

// Infix to Postfix conversion
int main() {
    char infix[100], postfix[100];
    int j = 0;

    cout << "Enter infix expression: ";
    cin >> infix;

    for (int i = 0; i < strlen(infix); i++) {

        char x = infix[i];

        // If operand, add to postfix
        if ((x >= 'A' && x <= 'Z') ||
            (x >= 'a' && x <= 'z') ||
            (x >= '0' && x <= '9')) {

            postfix[j++] = x;
        }

        // If opening bracket
        else if (x == '(') {
            push(x);
        }

        // If closing bracket
        else if (x == ')') {
            while (top != -1 && stack[top] != '(') {
                postfix[j++] = pop();
            }
            if (top != -1)
                pop();
        }

        // If operator
        else {
            while (top != -1 && stack[top] != '(' &&
                  (priority(stack[top]) > priority(x) ||
                  (priority(stack[top]) == priority(x) && x != '^'))) {

                postfix[j++] = pop();
            }

            push(x);
        }
    }

    // Pop remaining operators
    while (top != -1) {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    cout << "Postfix expression: " << postfix;

    return 0;
}