#include <stdio.h>
#include <string.h>
#include <math.h>
#include "rpn.h"

// Helper to run and print test results
void RunTest(char *name, char *expression, double expected) {
    double result;
    // We use a buffer because strtok modifies the input string
    char buffer[100];
    strncpy(buffer, expression, sizeof(buffer));

    int status = RPN_Evaluate(buffer, &result);

    printf("[%s] Testing: \"%s\"\n", name, expression);
    if (status != RPN_NO_ERROR) {
        printf("  Result: FAILED (Error Code: %d)\n\n", status);
    } else if (fabs(result - expected) < 1e-6) {
        printf("  Result: PASSED (Value: %.2f)\n\n", result);
    } else {
        printf("  Result: FAILED (Got %.2f, Expected %.2f)\n\n", result, expected);
    }
}

int main() {
    printf("--- Starting RPN Basic Tests ---\n\n");

    
    RunTest("Addition",       "3 4 +", 7.0);   // 3 + 4
    RunTest("Subtraction",    "10 2 -", 8.0);  // 10 - 2
    RunTest("Multiplication", "5 6 *", 30.0);  // 5 * 6
    RunTest("Division",       "8 2 /", 4.0);   // 8 / 2

    printf("--- Starting RPN Complex Tests ---\n\n");

    // Complex Examples
    RunTest("Complex 1", "3 4 + 5 6 + *", 77.0);       // (3+4)*(5+6) -> 7*11
    RunTest("Complex 2", "4 8 + 1 3 + /", 3.0);        // (4+8)/(1+3) -> 12/4
    RunTest("Complex 3", "28 6 2 4 * + /", 2.0);       // 28/(6+2*4)  -> 28/14
    RunTest("Complex 4", "4 2 5 * + 1 3 2 * + /", 2.0); // (4+2*5)/(1+3*2) -> 14/7

    return 0;
}