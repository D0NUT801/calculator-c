#ifndef PARSER_H
#define PARSER_H

extern double vars[26];

void parse(char **p, char op1, char op2);
void removeSpaces(char **p);
void removeBrackets(char **p);
double parseEval(char *equation);
void eval(double *result, double l, char op, double r);
void handleAssignment(char *equation);
double getVariable(char var);

#endif
