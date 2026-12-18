#include <iostream>
#include <cstring>
using namespace std;

int s[100];
int top = -1;

// Push element into stack
void push(int x) {
    s[++top] = x;
}

// Pop element from stack
int pop() {
    return s[top--];
}

// Calculate result
int calculate(int op1, int op2, char oper) {
    switch (oper) {
        case '+':
            return op2 + op1;

        case '-':
            return op2 - op1;

        case '*':
            return op2 * op1;

        case '/':
            return op2 / op1;
    }
    return 0;
}

// Postfix Evaluation
int post_eval(char post[]) {
    int i = 0;
    int op1, op2, res;
    char oper;

    while (post[i] != '\0') {
        if (isdigit(post[i])) {
            push(post[i] - '0');
        }
        else {
            oper = post[i];
            op1 = pop();
            op2 = pop();

            res = calculate(op1, op2, oper);
            push(res);
        }
        i++;
    }

    return pop();
}

int main() {
    char post[100];

    cout << "Enter Postfix Expression: ";
    cin >> post;

    cout << "Result = " << post_eval(post);

    return 0;
}
