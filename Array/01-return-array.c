#include <stdio.h>
#include <stdlib.h>

// 我們不能直接回傳函式內宣告的陣列的指標給其他函式
// 將 SHOW_ERROR 修改成 1 並重新編譯，可以執行具有錯誤的程式
//
// 當呼叫 create 時，程式會在 stack 區保留 int arr[5] 的記憶體
// 而當函式結束時，函式內部的記憶體會消失 (stack 區會清空)
// 原本指向 array 的指標，會指向已消失的空間
//
// 有幾種作法可以在函式中處理陣列
// 1. 使用全域變數或 static，這會讓陣列儲存於 data 區或 bss
//    區，其生命週期直到程式結束。不過這會讓程式具有許多負作用
// 2. 在 main 中宣告，並將指標傳遞給函式，函式僅負責修改，不負責管理生命週期。
//    這個方法其實不錯，因為他讓管理陣列的責任交給負責呼叫他的人
// 3. 使用 malloc, calloc 動態宣告，這會使陣列儲存於 heap 區，其生命週期
//    直到使用者手動呼叫 free 結束。使用者必需主動釋放，容易造成記憶體洩漏
//
// 可參考：https://stackoverflow.com/questions/11656532/returning-an-array-using-c

#define SHOW_ERROR 0
#if SHOW_ERROR
// --------------- ERROR ---------------
int* create() {
    int arr[5];
    for (int i = 0; i < 5; i++) {
        arr[i] = i;
    }
    return arr;
}
#else
int* create() {
    int* arr = malloc(sizeof(int) * 5);
    for (int i = 0; i < 5; i++) {
        arr[i] = i;
    }
    return arr;
}
#endif

int main() {
    int* tmp = create();
    for (int i = 0; i < 5; i++) {
        printf("tmp[%d] = %d\n", i, tmp[i]);
    }
#if !SHOW_ERROR
    free(tmp);
#endif
    return 0;
}