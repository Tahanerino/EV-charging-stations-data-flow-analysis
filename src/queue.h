#ifndef EV_QUEUE_H
#define EV_QUEUE_H
#include <stdbool.h>
#define QUEUE_CAPACITY 100
#define MAX_SIZE QUEUE_CAPACITY

typedef struct Queue {
    int items[QUEUE_CAPACITY];
    int front;
    int rear;
} Queue;
void initializeQueue(Queue *q);
bool isEmpty(Queue *q);
bool isFull(Queue *q);
void enqueue(Queue *q, int value);
void dequeue(Queue *q);
int peek(Queue *q);
void printQueue(Queue *q);
#endif
