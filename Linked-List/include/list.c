#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void list_init(struct list* l) {
    l->head = NULL;
    l->tail = NULL;
}

struct node* list_append(struct list* l, void* data) {
    struct node* n = malloc(sizeof(struct node));
    if (!n) {
        fprintf(stderr, "list_append error: malloc failed");
        exit(EXIT_FAILURE);
    }
    n->data = data;
    n->next = NULL;
    if (l->tail) {
        l->tail->next = n;
    } else {
        l->head = n;
        l->tail = n;
    }
    l->tail = n;
    return n;
}

void list_free(struct list* l) {
    for (struct node* p = l->head; p;) {
        struct node* next = p->next;
        free(p);
        p = next;
    }
}
