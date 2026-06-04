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
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
    strcpy_s(*p, strlen(temp) + 1, temp);
}
