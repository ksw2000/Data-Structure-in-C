// 01-basic.c shows the basic usage of linked list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char data[4];
    struct node* next;
};

struct node* create_node(const char* str) {
    struct node* n = malloc(sizeof(struct node));
    strcpy(n->data, str);
    n->next = NULL;
    return n;
}

int main() {
    struct node* head = create_node("BAT");
    struct node* tail = head;

    // append new node CAT
    tail->next = create_node("CAT");
    tail = tail->next;

    // append new node EAT
    tail->next = create_node("EAT");
    tail = tail->next;

    // append new node FAT
    tail->next = create_node("FAT");
    tail = tail->next;

    // print linked list
    for (struct node* p = head; p; p = p->next) {
        printf("%s -> ", p->data);
    }
    printf("NULL\n");
    // BAT -> CAT -> EAT -> FAT -> NULL

    // free the linked list
    for (struct node* p = head; p;) {
        struct node* next = p->next;
        free(p);
        p = next;
    }

    return 0;
}
