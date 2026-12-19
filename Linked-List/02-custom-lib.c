// 02-custom-lib.c shows the usage of our custom library in include/list.h
#include <stdio.h>
#include "list.h"

// struct list
//     struct node* head: 指向串列開頭
//     struct node* tail: 指向串列結尾
//
// struct node
//     void* data:  節點內容(你必需自己管理記憶體)
//     struct node* next:  指向下一個結點

int main() {
    // 透過自訂 lib 來宣告新的 LinkedList
    struct list l;

    // 進行初始化
    list_init(&l);

    // 在 l 中依序加入 BAT, CAT, EAT, FAT, HAT
    // 這些字串的生命週期隨程式結束因此我們不用特別處理
    list_append(&l, "BAT");
    list_append(&l, "CAT");
    list_append(&l, "EAT");
    list_append(&l, "FAT");
    list_append(&l, "HAT");

    // 結構體 LinkedList 中 first 指向 BAT, last 指向 HAT
    for (struct node* p = l.head; p; p = p->next) {
        printf("%s -> ", (char*)p->data);
    }
    printf("NULL\n");
    // BAT -> CAT -> EAT -> FAT -> HAT -> NULL

    list_free(&l);

    return 0;
}
