// 05-postfix-expression.c calculates the postfix expression by stack
// 本範例的後序式僅針對一個字元
// "12+" 代表 1+2=3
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

int compute(int a, int b, char op) {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            return a / b;
        case '%':
            return a % b;
    }
    fprintf(stderr, "compute error: unexpected op: %c\n", op);
    exit(EXIT_FAILURE);
}

int eval(char* expr) {
    stack s;
    stack_init(&s);

    for (char* c = expr; *c; c++) {
        if (*c >= '0' && *c <= '9') {
            // c is number
            int n = *c - '0';
            stack_push(&s, n);
        } else {
            int n1 = stack_pop(&s);
            int n2 = stack_pop(&s);
            stack_push(&s, compute(n2, n1, *c));
        }
    }
    int res = stack_pop(&s);
    stack_free(&s);
    return res;
}

int main() {
    char eq1[] = "62/3-42*+";
    printf("%d\n", eval(eq1));  // 8
    // (1) 6 2 / 3 - 4 2 * +
    // (2) 3 3 - 4 2 * +
    // (3) 0 4 2 * +
    // (4) 0 8 +
    // (5) 8

    char eq2[] = "59*8+";
    printf("%d\n", eval(eq2));  // 53
    // (1) 5 9 * 8 +
    // (2) 45 8 +
    // (3) 53

    char eq3[] = "59187%++*";
    printf("%d\n", eval(eq3));  // 55
    // (1) 5 9 1 8 7 % + + *
    // (2) 5 9 1 1 + + *
    // (3) 5 9 2 + *
    // (4) 5 11 *
    // (5) 55

    return 0;
}
