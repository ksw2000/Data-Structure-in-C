// 03-by-dynamic-array.c implements a stack by dynamic array
#include <stdio.h>
#include <stdlib.h>

typedef struct stack {
    int* list;
    int cap;
    int len;
} stack;

void stack_init(stack* s) {
    int cap = 8;
    s->list = calloc(cap, sizeof(int));
    if (!s->list) {
        fprintf(stderr, "stack_init error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
    s->cap = 8;
    s->len = 0;
}

void stack_push(stack* s, int val) {
    if (s->len == s->cap) {
        // enlarge the underlying list
        int* new_list = realloc(s->list, s->cap * 2 * sizeof(int));
        if (!new_list) {
            fprintf(stderr, "stack_push error: allocate new memory failed\n");
            exit(EXIT_FAILURE);
        }
        s->list = new_list;
        s->cap = s->cap * 2;
    }
    s->list[s->len++] = val;
}

int stack_pop(stack* s) {
    if (s->len == 0) {
        fprintf(stderr, "stack_pop error: stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return s->list[--s->len];
}

void stack_free(stack* s) {
    free(s->list);
    s->len = 0;
    s->cap = 0;
}

// print stack from bottom to top
void stack_print(stack* s) {
    printf("[");
    for (int i = 0; i < s->len; i++) {
        printf("%d", s->list[i]);
        if (i != s->len - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main() {
    stack s;
    stack_init(&s);

    // push 25 elements
    for (int i = 0; i < 25; i++) {
        stack_push(&s, i * 10);
    }
    stack_print(&s);
    // [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150,
    // 160, 170, 180, 190, 200, 210, 220, 230, 240]

    // pop 10 elements
    for (int i = 0; i < 10; i++) {
        stack_pop(&s);
    }
    stack_print(&s);
    // [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140]

    printf("popped: %d\n", stack_pop(&s));
    // popped: 140

    printf("popped: %d\n", stack_pop(&s));
    // popped: 130

    stack_print(&s);
    // [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120]

    stack_push(&s, 130);
    stack_push(&s, 140);
    stack_print(&s);
    // [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140]

    stack_free(&s);

    return 0;
}
