#ifndef LIST_H
#define LIST_H

struct node {
    void* data;
    struct node* next;
};

struct list {
    struct node* head;
    struct node* tail;
};

// initialize list
void list_init(struct list* l);

// list_append appends the element to the end of lined list `l` and return the
// pointer to end of node in `l`. You should manage the ownership of data.
struct node* list_append(struct list* l, void* data);

// list_free frees all nodes in the list. You must free the data in the node by
// yourself.
void list_free(struct list* l);
#endif