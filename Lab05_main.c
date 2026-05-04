/**
 * @file    Lab05_main_template.c
 *
 * @author   Arjun Bedi
 *
 * @date 4/29/26
 */
// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Course library.
#include "BOARD.h"

// User libraries.
#include "rpn.h"

// **** Set macros and preprocessor directives ****
// The lab calls for 60 characters of user input.
#define MAX_INPUT_LENGTH 60


int main() {

    BOARD_Init();

    // What follows is starter code. You will need to modify it!
    char rpn_sentence[MAX_INPUT_LENGTH + 2];
    double result;

    printf(
        "Welcome to CRUZID'S RPN calculator.  Compiled on %s %s \n",
        __DATE__,
        __TIME__
    );
    while (1) {
        printf("Enter floats and + - / * in RPN format:\n");

        if (fgets(rpn_sentence, sizeof(rpn_sentence), stdin) == NULL) {
            break; 
        }

        // Strip trailing newline left by fgets
        rpn_sentence[strcspn(rpn_sentence, "\n")] = '\0';

        // Capture the error code returned by the function
        int error_code = RPN_Evaluate(rpn_sentence, &result); // note for self: this works because result is stored as a pointer and only err val is returned

        // Switch case to handle all RPN error states
        switch (error_code) {
            case RPN_NO_ERROR:
                printf("result = %f\n", result);
                break;

            case RPN_ERROR_STACK_OVERFLOW:
                printf("Error: Stack overflow (too many numbers in calculation).\n");
                break;

            case RPN_ERROR_STACK_UNDERFLOW:
                printf("Error: Stack underflow (internal calculation error).\n");
                break;

            case RPN_ERROR_INVALID_TOKEN:
                printf("Error: Invalid token detected in input string.\n");
                break;

            case RPN_ERROR_DIVIDE_BY_ZERO:
                printf("Error: Division by zero is not allowed.\n");
                break;

            case RPN_ERROR_TOO_FEW_ITEMS_REMAIN:
                printf("Error: Mathematical operator lacks sufficient operands.\n");
                break;

            case RPN_ERROR_TOO_MANY_ITEMS_REMAIN:
                printf("Error: Too many items remain on stack (check your syntax).\n");
                break;

            default:
                printf("Error: An unknown error occurred (Code %d).\n", error_code);
                break;
        }
        
        printf("\n"); 
    }

    // while (1);  //I dont know where this came from but it seems like it can only cause problems 
}
