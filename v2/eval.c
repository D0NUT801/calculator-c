#include "parser.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double parseEval(char *equation) {
    double result = 0.0;
    char *p = equation;

    removeSpaces(&p);
    removeBrackets(&p);
    char *end;
    result = strtod(p, &end);
    if (*end == '\0') {
        return result;
    }
    parse(&p, '^', 0);
    parse(&p, '*', '/');
    parse(&p, '+', '-');
    result = strtod(p, NULL);

    return result;
}

void eval(double *result, double lvalue, char op, double rvalue) {
    switch (op) {
    case '+':
        *result = lvalue + rvalue;
        break;
    case '-':
        *result = lvalue - rvalue;
        break;
    case '*':
        *result = lvalue * rvalue;
        break;
    case '/':
        *result = lvalue / rvalue;
        break;
    case '^':
        *result = pow(lvalue, rvalue);
        break;
    default:
        break;
    }
}
