// 04-by-linked-list implements a queue by linked list.
#include <stdio.h>
#include <stdlib.h>

typedef struct element {
    char name[64];
    int height;

} element;

typedef struct node {
    element val;
    struct node* next;
} node;

typedef struct queue {
    node* rear;   // append to here
    node* front;  // remove from here
} queue;

void queue_init(queue* q) {
    q->rear = NULL;
    q->front = NULL;
}

void queue_free(queue* q) {
    for (node* current = q->front; current;) {
        node* next = current->next;
        free(current);
        current = next;
    }
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(queue* q, element e) {
    node* new_node = malloc(sizeof(node));
    if (!new_node) {
        fprintf(stderr, "enqueue error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
    new_node->val = e;
    new_node->next = NULL;
    if (!q->rear) {
        q->rear = new_node;
        q->front = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

element dequeue(queue* q) {
    if (!q->front) {
        fprintf(stderr, "dequeue error: queue is empty\n");
        exit(EXIT_FAILURE);
    }

    element tmp = q->front->val;
    node* next = q->front->next;
    free(q->front);
    q->front = next;
    // if you remove all element from queue, reset q->rear to avoid dangling
    // pointer
    if (!next) {
        q->rear = NULL;
    }
    return tmp;
}

void print_queue(const queue* q) {
    if (!q->front) {
        printf("(empty)\n");
        return;
    }
    for (node* current = q->front; current; current = current->next) {
        const element* e = &current->val;
        printf("(%s, %d) ", e->name, e->height);
    }
    printf("\n");
}

int main() {
    element list[] = {
        {"伊達さゆり", 150},   {"Liyuu", 167},      {"岬なこ", 152},
        {"ペイトン尚未", 158}, {"青山なぎさ", 155}, {"鈴原希実", 152},
        {"薮島朱音", 150},     {"大熊和奏", 155},   {"絵森彩", 164},
        {"結那", 163},         {"坂倉花", 157},
    };
    int list_length = sizeof(list) / sizeof(list[0]);

    queue q;
    queue_init(&q);
    for (int i = 0; i < list_length; i++) {
        enqueue(&q, list[i]);
    }
    print_queue(&q);
    // (伊達さゆり, 150) (Liyuu, 167) (岬なこ, 152) (ペイトン尚未, 158)
    // (青山なぎさ, 155) (鈴原希実, 152) (薮島朱音, 150) (大熊和奏, 155)
    // (絵森彩, 164) (結那, 163) (坂倉花, 157)

    for (int i = 0; i < 5; i++) {
        element e = dequeue(&q);
        printf("dequeue (%s, %d)\n", e.name, e.height);
    }
    // dequeue (伊達さゆり, 150)
    // dequeue (Liyuu, 167)
    // dequeue (岬なこ, 152)
    // dequeue (ペイトン尚未, 158)
    // dequeue (青山なぎさ, 155)

    print_queue(&q);
    // (鈴原希実, 152) (薮島朱音, 150) (大熊和奏, 155) (絵森彩, 164) (結那, 163)
    // (坂倉花, 157)

    for (int i = 0; i < 5; i++) {
        enqueue(&q, list[i]);
    }
    print_queue(&q);
    // (鈴原希実, 152) (薮島朱音, 150) (大熊和奏, 155) (絵森彩, 164) (結那, 163)
    // (坂倉花, 157) (伊達さゆり, 150) (Liyuu, 167) (岬なこ, 152)
    // (ペイトン尚未, 158) (青山なぎさ, 155)

    for (int i = 0; i < 11; i++) {
        dequeue(&q);
    }
    print_queue(&q);
    // (empty)

    for (int i = 0; i < 5; i++) {
        enqueue(&q, list[i]);
    }
    print_queue(&q);
    // (伊達さゆり, 150) (Liyuu, 167) (岬なこ, 152) (ペイトン尚未, 158)
    // (青山なぎさ, 155)

    queue_free(&q);
    return 0;
}
