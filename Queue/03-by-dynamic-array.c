// 03-by-dynamic-array implements a circular queue that can be enlarged in the
// run time.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct element {
    char name[128];
    int height;
} element;

typedef struct queue {
    int capacity;
    int length;
    int start;
    element* buffer;
} queue;

void queue_init(queue* q, int capacity) {
    if (capacity <= 0) {
        fprintf(stderr, "queue_init error: capacity should be larger than 0\n");
        exit(EXIT_FAILURE);
    }
    q->capacity = capacity;
    q->length = 0;
    q->start = 0;
    q->buffer = malloc(sizeof(element) * capacity);
    if (!q->buffer) {
        fprintf(stderr, "queue_init error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
}

void queue_free(queue* q) {
    free(q->buffer);
    memset(q, 0, sizeof(queue));
}

void enqueue(queue* q, element value) {
    if (q->length == q->capacity) {
        // enlarge the queue
        int capacity = q->capacity * 2;
        element* buffer = malloc(sizeof(element) * capacity);
        if (!buffer) {
            fprintf(stderr, "enqueue error: malloc failed\n");
            exit(EXIT_FAILURE);
        }
        // move old buffer to new buffer
        memcpy(buffer, q->buffer + q->start,
               (q->capacity - q->start) * sizeof(element));
        if (q->start) {
            memcpy(buffer + q->capacity - q->start, q->buffer,
                   q->start * sizeof(element));
        }
        free(q->buffer);
        q->buffer = buffer;
        q->capacity = capacity;
        q->start = 0;
    }
    q->buffer[(q->start + q->length) % q->capacity] = value;
    q->length++;
}

element dequeue(queue* q) {
    if (q->length == 0) {
        fprintf(stderr, "dequeue error: queue is empty\n");
        exit(EXIT_FAILURE);
    }
    element ret = q->buffer[q->start];
    q->length--;
    if (q->length == 0) {
        q->start = 0;
    } else {
        q->start = (q->start + 1) % q->capacity;
    }
    return ret;
}

void print_queue(const queue* q) {
    if (!q->length) {
        printf("(empty)\n");
        return;
    }
    for (int i = q->start; i < q->start + q->length; i++) {
        const element* e = &q->buffer[i % q->capacity];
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
    queue_init(&q, 4);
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
