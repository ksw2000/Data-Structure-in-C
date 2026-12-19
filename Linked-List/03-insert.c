// 03-insert.c shows how to append a new node to the end of a linked list.
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

void insert(struct list* l, struct node* insertAfterHere, void* data) {
    struct node* n = malloc(sizeof(struct node));
    n->data = data;
    // 檢查該 linked list 是否為空，若不為空則修改 insertAfterHere
    if (l->head) {
        n->next = insertAfterHere->next;
        insertAfterHere->next = n;
        // 注意如果 n 在最末尾，必需更新 tail 值
        if (!n->next) {
            l->tail = n;
        }
    } else {
        l->head = n;
        l->tail = n;
    }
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
    struct node* CAT = list_append(&l, "CAT");
    list_append(&l, "EAT");
    list_append(&l, "FAT");
    struct node* HAT = list_append(&l, "HAT");

    list_print(&l);
    // BAT -> CAT -> EAT -> FAT -> HAT -> NULL

    // 在該串列的 CAT 與 EAT 中插入 DAT
    insert(&l, CAT, "DAT");
    list_print(&l);
    // BAT -> CAT -> DAT -> EAT -> FAT -> HAT -> NULL

    // 在串列末尾 (HAT) 加入 IAT
    insert(&l, HAT, "IAT");
    // 此時 l->tail 必需更新成 IAT, 若無則後序 append 為出錯
    list_append(&l, "JAT");
    list_print(&l);
    // BAT -> CAT -> DAT -> EAT -> FAT -> HAT -> IAT -> JAT -> NULL

    list_free(&l);

    return 0;
}
