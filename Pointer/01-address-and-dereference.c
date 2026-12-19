#include <stdio.h>

int main() {
    int a = 10;
    // 利用 & 取得 a 的位置
    printf("a的值 %d , a的記憶體位置 %p\n", a, &a);
    // Output: (實際位址會隨執行環境變化)
    // a的值 10 , a的記憶體位置 0xffff96100020

    int* pointerA = &a;  // 利用 & 取址後型態從 int 變成 int*

    // 在指標變數前加上 * 就可以得到原本的值
    printf("pointerA 的值 (記憶體位置) %p\n", pointerA);
    printf("pointerA 位置上對應的值 %d\n", *pointerA);
    // 使用 * 取值 *pointerA (型態變為 int)

    // Output: (實際位址會隨執行環境變化)
    // pointerA 的值 (記憶體位置) 0xffff96100020
    // pointerA 位置上對應的值 10

    // int  變數名稱前加上 & 會變成 int*
    // int* 變數名稱前加上 * 會變回 int

    return 0;
}

// 不錯的教學文：
// http://yhhuang1966.blogspot.com/2017/09/c.html