// 01-by-static-array.c implements a very simple queue by a global array.
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE (128)

int queue[MAX_QUEUE_SIZE];

// Insert elements at rear, remove elements from front
int rear = -1;   // Index of the last inserted element (enqueue here)
int front = -1;  // Index before the first element (dequeue from here)

// enqueue adds element to the queue
void enqueue(int value) {
    if (rear == MAX_QUEUE_SIZE - 1) {
        fprintf(stderr, "enqueue error: the queue is full\n");
        exit(EXIT_FAILURE);
    }
    queue[++rear] = value;
}

int dequeue() {
    if (front == rear) {
        fprintf(stderr, "dequeue error: the queue is empty\n");
        exit(EXIT_FAILURE);
    }
    return queue[++front];
}

void print_queue() {
    if (front == rear) {
        printf("(empty)\n");
        return;
    }
    for (int i = front + 1; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    print_queue();
    // 10 20 30

    dequeue();
    print_queue();
    // 20 30

    dequeue();
    print_queue();
    // 30

    enqueue(40);
    print_queue();
    // 30 40

    return 0;
}
