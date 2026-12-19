#include <stdio.h>
#include <stdlib.h>
int main() {
    // 向 OS 取得一塊動態記憶體 (heap 區) 並記錄其回傳位址
    // 在 C 語言中 heap 區的記憶體在宣告後必需手動釋放
    // malloc 會回傳指向該記憶體最前面的指標
    // 若回傳為 NULL，代表向 OS 索取記憶體失敗
    // 現在電腦記憶體很大且我們範例都很小，不太會失敗

    // 將指標指向一大塊記憶體，比如 10 個 int 長
    int* arr = malloc(sizeof(int) * 10);
    if (!arr) {
        fprintf(stderr, "malloc failed!\n");
        return EXIT_FAILURE;
    }

    // 對 10 個 int 分別賦值
    // 一共有 arr, arr+1, arr+2, ..., arr+9 共 10 塊空間
    // 這裡的 +1 不是跳 1 個 byte，而是根據 arr 的型態 int*
    // 會跳 sizeof(int) 個 bytes。
    for (int i = 0; i < 10; i++) {
        *(arr + i) = i;  // 也可以寫成 arr[i] = i
    }

    // 我們把這個 arr 遍歷出來看看
    printf("arr = [");
    for (int i = 0; i < 10; i++) {
        printf("%d ", *(arr + i));  // *(arr + i) 也可以寫成 arr[i]
    }
    printf("]\n");
    // arr = [0 1 2 3 4 5 6 7 8 9 ]

    free(arr);

    // 我們也可以觀察在 stack 區段的 array 的位址的變化
    // stack 區的 array 不需要 free
    int in_stack_arr[] = {10, 12, 14};
    printf("in_stack_arr[0]'s address : %p\n", in_stack_arr);
    printf("in_stack_arr[1]'s address : %p\n", in_stack_arr + 1);
    printf("in_stack_arr[2]'s address : %p\n", in_stack_arr + 2);

    // Output: (實際位址會隨執行環境變化)
    // in_stack_arr[0]'s address : 0xffff88500020
    // in_stack_arr[1]'s address : 0xffff88500024
    // in_stack_arr[2]'s address : 0xffff88500028

    return 0;
}
