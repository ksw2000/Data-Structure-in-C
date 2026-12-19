#include <stdio.h>
#include <stdlib.h>

// struct 可以視為把多個變數綁定在一起
// 比如 rectangle 結構體中包含兩個 int 欄位分別為 height 與 weight
// 可參考:
// http://gundambox.github.io/2015/10/30/C%E8%AA%9E%E8%A8%80-struct%E3%80%81union%E3%80%81enum/
struct rectangle {
    int height;
    int width;
};

// 示範在函式中使用結構體，計算面積
int area(struct rectangle rec);

// 示範在函式中使用結構體指標，模擬旋轉長方形，將 height 與 width 交換
void rotate(struct rectangle* rec);

int main() {
    // 宣告一個結構體變數
    struct rectangle a;
    a.height = 10;
    a.width = 20;

    printf("rectangle a, height: %d width: %d\n", a.height, a.width);
    // rectangle a, height: 10 width: 20

    // 宣告一個結構體指標指向結構體變數
    struct rectangle* pa = &a;
    pa->height = 30;
    pa->width = 40;

    printf("rectangle a, height: %d width: %d\n", a.height, a.width);
    // rectangle a, height: 30 width: 40

    // 結構體使用 . 存取內部成員欄位
    // 結構體指標則使用 -> 存取內部成員欄位

    // 也可以直接在宣告時賦值
    struct rectangle b = {
        .height = 50,
        .width = 60,
    };
    printf("rectangle b, height: %d width: %d\n", b.height, b.width);
    // rectangle b, height: 50 width: 60

    // 賦值時按照順序也可以不用填寫欄位名稱
    struct rectangle c = {70, 80};
    printf("rectangle c, height: %d width: %d\n", c.height, c.width);
    // rectangle c, height: 70 width: 80

    // 呼叫 area 函式
    printf("rectangle c, area = %d\n", area(c));
    // rectangle c, area = 5600

    // 呼叫 rotate 函式
    rotate(&c);
    printf("rectangle c, height: %d width: %d\n", c.height, c.width);
    // rectangle c, height: 80 width: 70

    // 也可以搭配 malloc 宣告一個位於 heap 區的結構體
    struct rectangle* d = malloc(sizeof(struct rectangle));
    d->height = 90;
    d->width = 100;
    printf("rectangle d, height: %d width: %d\n", d->height, d->width);
    // rectangle d, height: 90 width: 100

    free(d);

    return 0;
}

int area(struct rectangle rec) {
    return rec.height * rec.width;
}

void rotate(struct rectangle* rec) {
    int tmp = rec->height;
    rec->height = rec->width;
    rec->width = tmp;
}
