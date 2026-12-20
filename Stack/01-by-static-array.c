// 01-by-static-array.c implements a stack by simple static array
#include <stdio.h>
#include <stdlib.h>

// 指定這個陣列的長度
#define MAX_STACK (100)

// 宣告一個長度為 MAX_STACK 的全域變數 stack
int stack[MAX_STACK];

// top 設為 -1 : 代表 stack 裡面沒有資料
// 如果 stack[0] 有資料但再上面就沒有 top 就是 0
// 如果 stack[1] 有資料但再上面就沒有 top 就是 1
// 如果 stack[2] 有資料但再上面就沒有 top 就是 2

int top = -1;

void push(int value) {
    // 因為最大只到 stack[MAX_STACK-1]
    // 所以當 top == MAX_STACK-1 時
    if (top == MAX_STACK - 1) {
        fprintf(stderr, "push error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    stack[++top] = value;
}

int pop() {
    // 當 top == -1 時還要再抓東西出來，一定是抓不出來啊
    if (top == -1) {
        fprintf(stderr, "pop error: stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return stack[top--];
}

// 方便我們觀察 stack 變化
void print_stack() {
    printf("[");
    for (int i = 0; i <= top; i++) {
        printf("%d", stack[i]);
        if (i != top) {
            printf(" ");
        }
    }
    printf("]\n");
}

int main() {
    push(10);
    print_stack();  // [10]
    push(20);
    print_stack();  // [10 20]
    push(30);
    print_stack();               // [10 20 30]
    printf("pop: %d\n", pop());  // pop: 30
    print_stack();               // [10 20]
    printf("pop: %d\n", pop());  // pop: 20
    print_stack();               // [10]
    push(40);
    print_stack();  // [10 40]

    return 0;
}
