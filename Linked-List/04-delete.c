// 04-delete.c shows how to delete a node in linked list.
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

void delete(struct list* l, struct node* nodeBeforeTarget) {
    // nodeBeforeTarget 為 NULL 代表刪除第一個節點
    // nodeAfterTarget 如果為空代表刪除的是最後一個節點，必需更新 l->tail
    if (nodeBeforeTarget) {
        struct node* target = nodeBeforeTarget->next;
        struct node* nodeAfterTarget = target->next;
        free(target);
        nodeBeforeTarget->next = nodeAfterTarget;
        if (!nodeAfterTarget) {
            l->tail = nodeBeforeTarget;
        }
    } else {
        struct node* target = l->head;
        struct node* nodeAfterTarget = target->next;
        free(target);
        l->head = nodeAfterTarget;
        if (!nodeAfterTarget) {
            l->tail = nodeBeforeTarget;
        }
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
    struct node* FAT = list_append(&l, "FAT");
    list_append(&l, "HAT");

    // (1) 原先的串列
    list_print(&l);
    // BAT -> CAT -> EAT -> FAT -> HAT -> NULL

    // (2) 試刪除 CAT 後的 EAT
    delete(&l, CAT);
    list_print(&l);
    // BAT -> CAT -> FAT -> HAT -> NULL

    // (3) 試刪除頭結點 BAT
    // 因為 BAT 前沒有節點所以我們用 NULL 來代替 nodeBeforeTarget
    delete(&l, NULL);
    list_print(&l);
    // CAT -> FAT -> HAT -> NULL

    // (4) 試刪除 HAT，測試 list 有正確運作
    delete(&l, FAT);
    list_print(&l);
    // CAT -> FAT -> NULL
    printf("l.tail = %s\n", (char*)l.tail->data);
    // l.tail = FAT

    // (5) 將 FAT 刪除
    delete(&l, CAT);
    list_print(&l);
    // CAT -> NULL

    // (6) 將 CAT 也刪除
    delete(&l, NULL);
    list_print(&l);
    // NULL

    printf("l.head %s NULL\n", !l.head ? "==" : "!=");
    // l.head == NUL
    printf("l.tail %s NULL\n", !l.tail ? "==" : "!=");
    // l.tail == NULL

    return 0;
}
