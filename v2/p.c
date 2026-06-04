#include "parser.h"
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char equation[100];

    while (1) {
        printf("> ");
        fgets(equation, sizeof(equation), stdin);

        if (strcmp(equation, "exit") == 0 || strcmp(equation, "exit\n") == 0) {
            break;
        } else if (strstr(equation, "=")) {
            handleAssignment(equation);
        } else {
            double result = parseEval(equation);
            printf("= %lf\n", result);
        }
    }

    return 0;
}
