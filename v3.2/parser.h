#ifndef PARSER_H
#define PARSER_H

#include <math.h>
#include <stdio.h>

extern double vars[26];

typedef struct {
  char *name;
  double (*func)(double);
} MathFunction;

extern MathFunction function_table[];

void parse(char **p, char op1, char op2);
void removeSpaces(char **p);
void removeBrackets(char **p);
double parseEval(char *equation);
void eval(double *result, double l, char op, double r);
void handleAssignment(char *equation);
double getVariable(char var);
void renameFunctions(char **p);

#endif
