#include <stdio.h>

void absolute(int* a) {
    if (*a < 0) {
        *a = -(*a);
    }
}

void swap(int* a, int* b) {
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    // 如何在 main 之外的地方修改 main 內的變數？
    // 把變數的位置傳給 main 以外的函式，只要有他們的地址就可以更動他們的值
    int num = -10;
    absolute(&num);  // absolute 接收到 num 的記憶體位置
    printf("num: %d\n", num);
    // num: 10

    // 我們也可以以此方式交換兩個變數
    int x = 37, y = 21;
    swap(&x, &y);  // swap 接收 x 和 y 的記憶體位置
    printf("x: %d , y: %d\n", x, y);
    // x: 21 , y: 37

    return 0;
}
