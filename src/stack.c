//References
// https://www.geeksforgeeks.org/c/implement-stack-in-c/

#include<stdio.h>
#include <stdbool.h> 
#define MAX_SIZE 100 // define a max size for the stack for security purposes

typedef struct Stack {
    int arr[MAX_SIZE];
    int top;
} Stack;

//Initialize the stack
void initialize(Stack *stack) {
    stack->top = -1;
}

//Check if the stack is empty

bool isEmpty (Stack *stack) {
    if (stack->top == -1) {
        return true;
    }
    return false;
}

//Check if the stack is full 
bool isFull(Stack *stack) {
    if (stack->top >= MAX_SIZE - 1){
        return true;
    }
    return false;
}

//Push an element in the stack
void push (Stack *stack, int value) {
    if(isFull(stack)) {
        printf("Stack overflow");
        return;
    }
    stack->arr[++stack->top] = value;
}

// Pop an element from the stack
int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow");
        return -1 ;
    }
    int popped = stack->arr[stack->top];
    stack->top--;
    return popped;
}

//Peek the top element of the stack
int peek(Stack *stack) {
    if (isEmpty(stack)){
        printf("Stack is empty");
        return -1;
    }
    return stack->arr[stack->top];
}