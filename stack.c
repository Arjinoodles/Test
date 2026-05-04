#include "stack.h"
#include <stdio.h>
void StackInit(struct Stack *stack) {
    stack->currentItemIndex = -1; // Standard for an empty stack 
    stack->initialized = TRUE;    // Use constant from BOARD.h 
}


int StackPush(struct Stack *stack, double value) {
    if (stack->initialized != TRUE || StackIsFull(stack)) {
        return STANDARD_ERROR; // Defined in BOARD.h 
    }
    stack->currentItemIndex++;
    stack->stackItems[stack->currentItemIndex] = value;
    return SUCCESS;
}

int StackPop(struct Stack *stack, double *value) {
    // 1. Safety Gate
    if (stack == NULL || stack->initialized != TRUE) {
        return STANDARD_ERROR;
    }

    // 2. Underflow Check
    if (StackIsEmpty(stack)) { 
        return STANDARD_ERROR; 
    }

    // 3. Data Retrieval
    // Assuming currentItemIndex points to the actual top element
    *value = stack->stackItems[stack->currentItemIndex]; 
    
    // 4. Pointer Update
    stack->currentItemIndex--;
    
    return SUCCESS;
}
int StackIsEmpty(const struct Stack *stack) {
    if (stack->initialized == TRUE && stack->currentItemIndex == -1) {
        return TRUE;
    }
    return FALSE;
}
int StackIsFull(const struct Stack *stack) {
    if (stack->initialized == TRUE && stack->currentItemIndex == (STACK_SIZE - 1)) {
        return TRUE;
    }
    return FALSE;
}
int StackGetSize(const struct Stack *stack) {
    if (stack->initialized != TRUE) {
        return SIZE_ERROR; // Defined as -1 in BOARD.h 
    }
    // If index is -1, size is 0. If index is 0, size is 1.
    return (stack->currentItemIndex + 1); 
}