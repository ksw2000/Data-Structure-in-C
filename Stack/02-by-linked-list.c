// 02-by-linked-list.c implements a stack by linked list
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int val;
    struct node* next;
} node;

typedef struct stack {
    node* top;
} stack;

void stack_init(stack* s) {
    s->top = NULL;
}

// stack_push pushes new value into the top of stack
void stack_push(stack* s, int val) {
    node* n = malloc(sizeof(node));
    if (!n) {
        fprintf(stderr, "stack_push error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
    n->val = val;
    n->next = s->top;
    s->top = n;
}

// stack_pop pops the stack from top and returns the popped val
int stack_pop(stack* s) {
    if (!s->top) {
        fprintf(stderr, "stack_pop error: stack is empty\n");
        exit(EXIT_FAILURE);
    }
    int val = s->top->val;
    node* n = s->top;
    s->top = s->top->next;
    free(n);
    return val;
}

// stack_print prints the stack from top to bottom
void stack_print(stack* s) {
    for (node* p = s->top; p; p = p->next) {
        printf("%d -> ", p->val);
    }
    printf("NULL\n");
}

void stack_free(stack* s) {
    for (node* p = s->top; p;) {
        node* next = p->next;
        free(p);
        p = next;
    }
}

int main() {
    stack s;

    // initialize the stack
    stack_init(&s);
    

    stack_push(&s, 10);
    stack_push(&s, 20);
    stack_push(&s, 30);
    stack_push(&s, 40);
    stack_print(&s);
    // 40 -> 30 -> 20 -> 10 -> NULL

    printf("popped: %d\n", stack_pop(&s));
    // popped: 40

    printf("popped: %d\n", stack_pop(&s));
    // popped: 30

    stack_print(&s);
    // 20 -> 10 -> NULL

    stack_push(&s, 30);
    stack_push(&s, 40);
    stack_print(&s);
    // 40 -> 30 -> 20 -> 10 -> NULL

    stack_free(&s);

    return 0;
}
