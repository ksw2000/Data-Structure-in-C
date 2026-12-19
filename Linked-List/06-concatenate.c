// 06-concatenate.c shows how to concatenate two linked lists.
#include <stdio.h>
#include "list.h"

// concatenate appends src into the end of dest
// src will be reset after concatenate
void concatenate(struct list* dest, struct list* src) {
    // 當 dest 串列不為空時直接將來源其結尾 next 指向 src 串列的頭
    if (dest->tail) {
        dest->tail->next = src->head;
        dest->tail = src->tail;
    } else {
        // 若 dest 為空則直接將 dest 的頭指向 src 的頭，dest的尾指向 src 的尾
        dest->head = src->head;
        dest->tail = src->tail;
    }
    src->head = NULL;
    src->tail = NULL;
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

    printf("l: \t");
    list_print(&l);
    // BAT -> CAT -> EAT -> FAT -> NULL

    struct list m;
    list_init(&m);
    list_append(&l, "HAT");
    list_append(&l, "JAT");
    list_append(&l, "LAT");
    list_append(&l, "MAT");

    printf("m: \t");
    list_print(&m);
    // HAT -> JAT -> LAT -> MAT -> NULL

    printf("l + m: \t");
    concatenate(&l, &m);
    list_print(&l);
    // BAT -> CAT -> EAT -> FAT -> HAT -> JAT -> LAT -> MAT -> NULL

    list_free(&l);
    return 0;
}
