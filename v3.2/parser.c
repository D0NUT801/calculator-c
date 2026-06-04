#include "parser.h"
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double vars[26] = {0.0};

MathFunction function_table[] = {{"sin", sin},   {"cos", cos},   {"tan", tan},
                                 {"log", log},   {"sqrt", sqrt}, {"exp", exp},
                                 {"asin", asin}, {"acos", acos}, {"atan", atan},
                                 {"sinh", sinh}, {"cosh", cosh}, {"tanh", tanh},
                                 {NULL, NULL}};

void parse(char **p, char opcode1, char opcode2) {
  char *src = *p;
  char temp[1000] = {0};
  char *dst = temp;
  double Lresult = 0.0;
  char op = 0;
  double Rresult = 0.0;
  double Fresult = 0.0;
  bool first = true;
  bool isLeftVar = false;
  char leftLetter = 0;

  while (*src) {
    if (first == true) {
      if (isalpha(*src)) {
        Lresult = getVariable((char)tolower(*src));
        isLeftVar = true;
        leftLetter = *src;
        src++;
      } else {
        Lresult = strtod(src, &src);
      }
      first = false;
    }

    op = *src;
    src++;
    if (op == opcode1 || op == opcode2) {
      if (isalpha(*src)) {
        Rresult = getVariable((char)tolower(*src));
        src++;
      } else {
        Rresult = strtod(src, &src);
      }
      eval(&Fresult, Lresult, op, Rresult);
      Lresult = Fresult;
      isLeftVar = false;
    } else {
      if (isLeftVar) {
        *dst++ = leftLetter;
      } else {
        dst += sprintf(dst, "%lf", Lresult);
      }

      *dst++ = op;

      if (isalpha(*src)) {
        Rresult = getVariable((char)tolower(*src));
        Lresult = Rresult;
        isLeftVar = true;
        leftLetter = *src;
        src++;
      } else {
        Rresult = strtod(src, &src);
        Lresult = Rresult;
        isLeftVar = false;
      }
    }
  }

  if (isLeftVar) {
    *dst++ = leftLetter;
  } else {
    dst += sprintf(dst, "%lf", Lresult);
  }

  *dst = '\0';
  strcpy_s(*p, strlen(temp) + 1, temp);
}

void handleAssignment(char *equation) {
  char *src = equation;
  int index;
  double value;

  removeSpaces(&src);
  renameFunctions(&src);
  removeBrackets(&src);

  if (isalpha(src[0]) && src[1] == '=') {
    index = src[0] - 'a';
    value = parseEval(src + 2);
    vars[index] = value;
    printf("%c = %lf\n", src[0], value);
    equation = src;
  }
}

double getVariable(char var) {
  int index = var - 'a';
  double value = vars[index];
  return value;
}
