    #include <string.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include "rpn.h"
    #include "stack.h"

    int RPN_Evaluate(char *rpn_string, double *result) {
    // Basic null check for the input string
    if (rpn_string == NULL) {
        return RPN_ERROR_TOO_FEW_ITEMS_REMAIN;
    }

    struct Stack stack;
    StackInit(&stack);

    char *token = strtok(rpn_string, " ");
    double op1, op2, res;

    while (token != NULL) {
        // Handle Operators (+, -, *, /)
        if (strlen(token) == 1 && strpbrk(token, "+-*/") != NULL) {
            // Attempt to get operands for the operation
            if (StackPop(&stack, &op2) == STANDARD_ERROR) {
                return RPN_ERROR_STACK_UNDERFLOW;
            }
            if (StackPop(&stack, &op1) == STANDARD_ERROR) {
                return RPN_ERROR_STACK_UNDERFLOW;
            }

            // Perform calculation
            switch (*token) {
                case '+': res = op1 + op2; break;
                case '-': res = op1 - op2; break;
                case '*': res = op1 * op2; break;
                case '/':
                    if (op2 == 0.0) {
                        return RPN_ERROR_DIVIDE_BY_ZERO;
                    }
                    res = op1 / op2;
                    break;
                default:
                    return RPN_ERROR_INVALID_TOKEN;
            }

            // Push the result back to the stack
            if (StackPush(&stack, res) == STANDARD_ERROR) {
                return RPN_ERROR_STACK_OVERFLOW;
            }
        } 
        // Handle Numbers
        else {
            char *endptr;
            res = strtod(token, &endptr);
            
            // Check if the token was a valid number. 
            // If endptr points to the start, no conversion happened.
            // If *endptr is not NULL, there was trailing garbage (e.g., "12a").
            if (endptr == token || *endptr != '\0') {
                return RPN_ERROR_INVALID_TOKEN;
            }

            if (StackPush(&stack, res) == STANDARD_ERROR) {
                return RPN_ERROR_STACK_OVERFLOW;
            }
        }
        token = strtok(NULL, " ");
    }

    // Final Validation:
    // After processing all tokens, there should be exactly one value on the stack.
    int finalSize = StackGetSize(&stack);
    
    if (finalSize > 1) {
        return RPN_ERROR_TOO_MANY_ITEMS_REMAIN;
    } 
    
    if (finalSize < 1) {
        // This covers empty strings or strings containing only spaces
        return RPN_ERROR_TOO_FEW_ITEMS_REMAIN;
    }

    // Successfully retrieve the final result
    StackPop(&stack, result);
    return RPN_NO_ERROR;
}



    int ProcessBackspaces(char *rpn_sentence) {
        int readIndex = 0;
        int writeIndex = 0;

        while (rpn_sentence[readIndex] != '\0') {
            if (rpn_sentence[readIndex] == '\b') {
                // If backspace, move write pointer back (but not past index 0)
                if (writeIndex > 0) {
                    writeIndex--;
                }
            } else {
                // Copy character to the write position
                rpn_sentence[writeIndex] = rpn_sentence[readIndex];
                writeIndex++;
            }
            readIndex++;
        }

        // Null-terminate the new shorter string
        rpn_sentence[writeIndex] = '\0';

        return writeIndex; // Return the new length
    }