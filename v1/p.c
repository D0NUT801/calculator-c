#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char equation[100];

void eval(double *lvalue, char op, double rvalue);
double parseEval(double x);
double f(double x);

void eval(double *lvalue, char op, double rvalue) {
    switch (op) {
        case '+':
            *lvalue += rvalue;
            break;
        case '-':
            *lvalue -= rvalue;
            break;
        case '*':
            *lvalue *= rvalue;
            break;
        case '/':
            *lvalue /= rvalue;
            break;
        case '^':
            *lvalue = pow(*lvalue, rvalue);
            break;
        default:
            break;
    }
}

double parseEval(double x) {
    double result = 0.0;
    char *p = equation;

    if (*p == 'x' || *p == 'X') {
        result = x;
        p++;
    } else {
        result = strtod(p, &p);
    }

    while (*p) {
        if (isspace(*p)) {
            p++;
            continue;
        }
        if (*p=='+' || *p=='-' || *p=='*' || *p=='/' || *p=='^') {
            char op;
            double rvalue;

            op = *p;
            p++;
            
            while (isspace(*p)) p++;

            if (*p == 'x' || *p == 'X') {
                rvalue = x;
                p++;
            } else {
                rvalue = strtod(p, &p);
            }

            eval(&result, op, rvalue);

        }
        else {
            p++;
        }        
    }

    return result;
}

double f(double x) {
    return parseEval(x);
}

int main(void) {
    double x;

    printf("Enter the equation: ");
    fgets(equation, sizeof(equation), stdin);
    printf("Enter value of x: ");
    scanf_s("%lf", &x);
    printf("The result is: %lf\n", f(x));

    return 0;
}
