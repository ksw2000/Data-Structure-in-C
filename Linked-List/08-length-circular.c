// 08-length-circular.c shows how to compute the length of circular linked list
#include <stdio.h>

struct node {
    int data;
    struct node* next;
};
typedef struct node* Node;

void insert_front(Node* last, Node insertThis) {
    if (!(*last)) {
        *last = insertThis;
        insertThis->next = insertThis;
    } else {
        insertThis->next = (*last)->next;
        (*last)->next = insertThis;
    }
}

int length(Node last) {
    if (!last) {
        return 0;
    }
    int count = 1;
    for (Node p = last->next; p != last; p = p->next) {
        count++;
    }
    return count;
}

int main() {
    struct node A = {10, NULL};
    struct node B = {20, NULL};
    struct node C = {30, NULL};
    struct node D = {40, NULL};
    struct node E = {50, NULL};
    struct node F = {60, NULL};

    Node last = NULL;
    insert_front(&last, &A);
    insert_front(&last, &B);
    insert_front(&last, &C);

    // C -> B -> A
    printf("length of circular linked list: %d\n", length(last));
    // length of circular linked list: 3
    insert_front(&last, &D);
    insert_front(&last, &E);
    insert_front(&last, &F);

    // F -> E -> D -> C -> B -> A
    printf("length of circular linked list: %d\n", length(last));
    // length of circular linked list: 6

    last = NULL;
    printf("length of circular linked list: %d\n", length(last));
    // length of circular linked list: 0

    return 0;
}
