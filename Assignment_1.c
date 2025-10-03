#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int applyOp(int a, int b, char op, int *error) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                *error = 1; 
                return 0;
            }
            return a / b; 
    }
    return 0;
}

int evaluate(char* tokens, int *error) {
    int i;
    int values[MAX], valTop = -1;
    char ops[MAX]; 
    int opTop = -1;

    for (int i = 0; tokens[i] != '\0'; i++) {
        if (tokens[i] == ' ') continue;
    
        else if (isdigit(tokens[i])) {
            int val = 0;
            while (i < strlen(tokens) && isdigit(tokens[i])) {
                val = (val * 10) + (tokens[i] - '0');
                i++;
            }
            i--; 
            values[++valTop] = val;
        }

        else if (tokens[i] != '+' && tokens[i] != '-' && 
                 tokens[i] != '*' && tokens[i] != '/') {
            *error = 2; 
            return 0;
        }

        else {
            while (opTop != -1 && precedence(ops[opTop]) >= precedence(tokens[i])) {
                int val2 = values[valTop--];
                int val1 = values[valTop--];
                char op = ops[opTop--];

                int result = applyOp(val1, val2, op, error);
                if (*error) return 0;
                values[++valTop] = result;
            }
            ops[++opTop] = tokens[i];
        }
    }

    while (opTop != -1) {
        int val2 = values[valTop--];
        int val1 = values[valTop--];
        char op = ops[opTop--];

        int result = applyOp(val1, val2, op, error);
        if (*error) return 0;
        values[++valTop] = result;
    }

    return values[valTop];
}

int main() {
    char expression[MAX];

    printf("Enter expression: ");
    if (!fgets(expression, MAX, stdin)) {
        printf("Error: Invalid input.\n");
        return 0;
    }

    expression[strcspn(expression, "\n")] = '\0';

    int error = 0;
    int result = evaluate(expression, &error);

    if (error == 1) {
        printf("Error: Division by zero.\n");
    } else if (error == 2) {
        printf("Error: Invalid expression.\n");
    } else {
        printf("%d\n", result);
    }

    return 0;
}
