// 05-reverse.c shows how to reverse a linked list.
#include <stdio.h>
#include "list.h"

void reverse(struct list* l) {
    struct node* trail;
    struct node* middle;
    struct node* lead = l->head;
    middle = NULL;
    while (lead) {
        trail = middle;
        middle = lead;
        lead = lead->next;
        middle->next = trail;
    }

    struct node* tmp = l->head;
    l->head = middle;
    l->tail = tmp;
    /*
        課本實作上使用三個指標
        trail:  持續指向新的 linked list 的開頭
        middle: 暫時存取lead，並使lead接上trail
        lead:   走訪原本的 linked list

        while(lead){
            trail = middle;         // trail 暫存 middle
            middle = lead;          // middle 暫存 lead
            lead = lead->next;      // 每次迭代時 lead 走訪原串列的下個節點
            middle->next = trail    // 將走訪到的原串列節點加回新串列
        }

        課本上的作法非常精簡
        Fundamentals of Data Structure in C p.171 Program 4.16
    */
}

void list_print(const struct list* l) {
    for (const struct node* p = l->head; p; p = p->next) {
        printf("%s -> ", (char*)(p->data));
    }
    printf("NULL\n");
}

int main() {
    struct list l;
    list_init(&l);
    list_append(&l, "BAT");
    list_append(&l, "CAT");
    list_append(&l, "EAT");
    list_append(&l, "FAT");
    list_append(&l, "HAT");

    printf("original: \t");
    list_print(&l);
    // BAT -> CAT -> EAT -> FAT -> HAT -> NULL

    reverse(&l);
    printf("inverted: \t");
    list_print(&l);
    // HAT -> FAT -> EAT -> CAT -> BAT -> NULL

    // ---------- For edge case: empty list ----------
    struct list l2;
    list_init(&l2);
    reverse(&l2);
    list_print(&l2);
    // NULL

    // ---------- For edge case: only one node ----------
    struct list l3;
    list_init(&l3);
    list_append(&l3, "BAT");

    printf("original: \t");
    list_print(&l3);
    // original:       BAT -> NULL

    reverse(&l3);
    printf("inverted: \t");
    list_print(&l3);
    // inverted:       BAT -> NULL

    list_free(&l);
    list_free(&l2);
    list_free(&l3);
    return 0;
}
