// Building a queue in C for the BFS
//Reference: https://www.geeksforgeeks.org/c/queue-in-c/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX_SIZE 100

// Queue structure
typedef struct Queue {
    int items[MAX_SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q){
    q->front = 0;
    q->rear = 0;
}

bool isEmpty(Queue *q) {
    return q->front == q->rear;
}

bool isFull(Queue *q) {
    if (q->rear == MAX_SIZE) {
        return 1;
    }
    return 0;
}

// Add an element to the queue (enqueue)
void enqueue(Queue *q, int value) {
    if (q->rear >= MAX_SIZE) {
        printf("Queue is full\n");
        return;
    }
    q->items[q->rear++] = value;
}



// Remove an element from the queue (dequeue)
void dequeue (Queue* q){
    if(isEmpty(q)) {
        printf("Queue is empty, nothing to dequeue");
        return;
    }
    q->front++;
    return;
}

// Get the element at the front of the queue

int peek(Queue *q){
    if (isEmpty(q)){
        printf("Queue is empty, nothing to peek");
        return -1;
    }
    return q->items[q->front];
}

// Print the queue

void printQueue(Queue *q) {
    if(isEmpty(q)) {
        printf("Queue is empty, nothing to print");
        return;
    }
    for (int i = q->front + 1; i < q->rear; i++) {
        printf("%d", q->items[i]);
    }
    printf("\n");
}
