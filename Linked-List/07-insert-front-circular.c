// 07-insert-front-circular.c shows hot to insert a new node at the beginning of
// a circular linked list. 
// Note that this example uses a circular linked list.
#include <stdio.h>

struct node {
    int data;
    struct node* next;
};
typedef struct node* Node;

void insert_front(Node* last, Node insertThis) {
    // 如果 *last 為 NULL (鍵結串列為空)
    if (!(*last)) {
        *last = insertThis;
        insertThis->next = insertThis;
    } else {
        // insertThis->next = 該陣列最前方
        // 訪陣列最前方即最後方的 next
        // A → B → C → D
        // ↑ ← ← ← ← ← ↓
        insertThis->next = (*last)->next;

        // 重新記錄陣列最前方是哪個點
        (*last)->next = insertThis;
    }
}

/*
    為什麼 insert_front 第一個參數要用 Node* 不用 Node？
    更直白的說，為什麼有些要用指標傳入，有些不用？
    因為當 lastnode 為空時我們必需要更動 lastnode 的值，即：

    *last = insertThis;

    如果我們用 Node 當參數傳入，我們無法直接更動其值，所以要用 Node*
*/

int main() {
    struct node A = {10, NULL};
    struct node B = {20, NULL};
    struct node C = {30, NULL};
    struct node D = {40, NULL};

    Node last = NULL;
    insert_front(&last, &A);
    insert_front(&last, &B);
    insert_front(&last, &C);
    insert_front(&last, &D);

    // 走訪
    Node current;
    if (last) {
        for (current = last->next; current != last; current = current->next) {
            printf("%d -> ", current->data);
        }
        current = last;
        printf("%d -> ", current->data);
    }
    printf("NULL\n");
    // 40 -> 30 -> 20 -> 10 -> NULL

    return 0;
}
