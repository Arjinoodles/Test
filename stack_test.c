/**
 * @file    stack_test.c
 *
 * @author  Arjun Bedi
 *
 * @date    4/29
 */

// **** Include libraries here ****

#include <stdio.h>
#include "BOARD.h"
#include "stack.h"

// #define CRUZID "arbedi"
int main()
{
    BOARD_Init();

    printf("\n###### Beginning arbedi's stack test harness: ####\n\n");

    struct Stack testStack = {};
    double poppedValue;

    // --- Test StackInit ---
    // printf("Does StackInit() set the currentItemIndex and initialized flag appropriately?\n");
    StackInit(&testStack);
    if (testStack.currentItemIndex == -1 && testStack.initialized == TRUE) {
        printf("PASSED\n"); //would normally use a try catch loop but idc rn 
    } else {
        printf("FAILED\n");
    }

    // --- Test StackIsEmpty ---
    // printf("Does StackIsEmpty() report true on a fresh stack?\n");
    if (StackIsEmpty(&testStack) == TRUE) {
        printf("PASSED\n");
    } else {
        printf("FAILED\n");
    }

    // --- Test StackPush ---
    // printf("Does StackPush() add an element and update size?\n");
    int pushResult = StackPush(&testStack, 5.5);
    if (pushResult == SUCCESS && testStack.stackItems[0] == 5.5 && StackGetSize(&testStack) == 1) {
        printf("PASSED\n");
    } else {
        printf("FAILED\n");
    }

    // --- Test StackPop ---
    // printf("Does StackPop() return the correct value and decrement index?\n");
    int popResult = StackPop(&testStack, &poppedValue);
    if (popResult == SUCCESS && poppedValue == 5.5 && StackIsEmpty(&testStack) == TRUE) {
        printf("PASSED\n");
    } else {
        printf("FAILED\n");
    }

    // --- Test Stack Underflow ---
    // printf("Does StackPop() fail gracefully on an empty stack?\n");
    if (StackPop(&testStack, &poppedValue) == STANDARD_ERROR) {
        printf("PASSED\n");
    } else {
        printf("FAILED\n");
    }

    // --- Test Stack Overflow ---
    // printf("Does StackIsFull() and StackPush() handle a full stack?\n");
    int i;
    // Fill the stack to capacity
    for (i = 0; i < STACK_SIZE; i++) {
        StackPush(&testStack, (double)i);
    }
    
    if (StackIsFull(&testStack) == TRUE) {
        if (StackPush(&testStack, 999.9) == STANDARD_ERROR) {
            printf("PASSED\n");
        } else {
            printf("FAILED: Pushed to a full stack\n");
        }
    } else {
        printf("FAILED: Stack not recognized as full\n");
    }

    // --- Test StackGetSize ---
    // printf("Does StackGetSize() report %d for a full stack?\n", STACK_SIZE);
    if (StackGetSize(&testStack) == STACK_SIZE) {
        printf("PASSED\n");
    } else {
        printf("FAILED\n");
    }

    printf("\n###### Test Harness Finished ######\n");

    BOARD_End();
    while (1);
    return 0;   
}