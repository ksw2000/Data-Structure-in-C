// 02-circular.c implements a very simple circular queue
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE (11)

typedef struct element {
    char name[128];
    int height;
} element;

// 這裡的設計是保留第一個 index 和總長度來設計
// 因此 MAX_QUEUE_SIZE = 11 實際就是能裝 11 個元素
// 另一個設計是使用 rear, front 兩個 index 維護
// 這種設計的缺點是 Queue 必需留一個空間判斷是否已滿
// 優點是當有兩個執行緒分別 enqueue, dequeue 
// 時，因為分別修改兩個指標，所以不需要額外的鎖
typedef struct queue {
    int start;
    int length;
    element buffer[MAX_QUEUE_SIZE];
} queue;

void queue_init(queue* q) {
    q->start = 0;
    q->length = 0;
}

void enqueue(queue* q, element value) {
    if (q->length == MAX_QUEUE_SIZE) {
        fprintf(stderr, "enqueue error: queue is full\n");
        exit(EXIT_FAILURE);
    }
    q->buffer[(q->start + q->length) % MAX_QUEUE_SIZE] = value;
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
        q->start = (q->start + 1) % MAX_QUEUE_SIZE;
    }
    return ret;
}

void print_queue(const queue* q) {
    if (!q->length) {
        printf("(empty)\n");
        return;
    }
    for (int i = q->start; i < q->start + q->length; i++) {
        const element* e = &q->buffer[i % MAX_QUEUE_SIZE];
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

    return 0;
}
