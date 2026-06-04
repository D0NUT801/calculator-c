#include "parser.h"
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void removeSpaces(char **p) {
  char *src = *p, *dst = *p;
  while (*src) {
    if (!isspace(*src)) {
      *dst++ = *src;
    }
    src++;
  }
  *dst = '\0';
}

void removeBrackets(char **p) {
  char *src = *p;
  char temp[1000] = {0};
  char *dst = temp;

  while (*src) {
    if (*src == '(') {
      src++;
      char bracketContent[1000] = {0};
      char *bcDst = bracketContent;
      int bracketcount = 1;

      while (*src && bracketcount > 0) {
        if (*src == '(') {
          bracketcount++;
        } else if (*src == ')') {
          bracketcount--;
        }
        if (bracketcount > 0) {
          *bcDst++ = *src;
        }
        src++;
      }
      *bcDst = '\0';
      double bracketResult = parseEval(bracketContent);
      dst += sprintf(dst, "%lf", bracketResult);
    } else if (*src == '$') {
      src++;
      unsigned long long funcIndex = strtoull(src, &src, 10);
      src++;
      char bracketContent[1000] = {0};
      char *bcDst = bracketContent;
      int bracketcount1 = 1;

      while (*src && bracketcount1 > 0) {
        if (*src == '(') {
          bracketcount1++;
        } else if (*src == ')') {
          bracketcount1--;
        }
        if (bracketcount1 > 0) {
          *bcDst++ = *src;
        }
        src++;
      }
      *bcDst = '\0';
      double bracketResult =
          function_table[funcIndex].func(parseEval(bracketContent));
      dst += sprintf(dst, "%lf", bracketResult);
    } else {
      *dst++ = *src++;
    }
  }
  *dst = '\0';
  strcpy_s(*p, strlen(temp) + 1, temp);
}

void renameFunctions(char **p) {
  int i = 0;
  char *src = *p;
  char temp[1000] = {0};
  char *dst = temp;
  bool found;

  while (src[i]) {
    found = false;
    for (int f = 0; function_table[f].name != NULL; f++) {
      unsigned long long len = strlen(function_table[f].name);
      if (strncmp(&src[i], function_table[f].name, len) == 0) {
        dst += sprintf(dst, "$%d", f);
        i += len;
        found = true;
        break;
      }
    }

    if (!found) {
      if (strncmp(&src[i], "pi", 2) == 0) {
        dst += sprintf(dst, "3.141592653589793");
        i += 2;
      } else {
        *dst++ = src[i++];
      }
    } else {
      *dst++ = src[i++];
    }
  }
  *dst = '\0';
  strcpy_s(*p, strlen(temp) + 1, temp);
}
