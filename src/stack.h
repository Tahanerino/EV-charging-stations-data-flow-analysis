#ifndef EV_STACK_H
#define EV_STACK_H
#include <stdbool.h>
#define STACK_CAPACITY 100
#define MAX_SIZE STACK_CAPACITY

typedef struct Stack {
    int arr[STACK_CAPACITY];
    int top;
} Stack;
void initialize(Stack *stack);
bool isStackEmpty(Stack *stack);
bool isStackFull(Stack *stack);
void pushStack(Stack *stack, int value);
int popStack(Stack *stack);
int peekStack(Stack *stack);
#endif
