#include <stdio.h>

struct rectangle {
    int height;
    int width;
} a, b, c;  // 直接在結構體後做宣告全域變數 (bss 區)

struct rectangle d = {
    .height = 70,
    .width = 80,
};  // 也可以在全域初始化變數 (data 區)

int main() {
    a.height = 10;
    a.width = 20;

    b.height = 30;
    b.width = 40;

    c.height = 50;
    c.width = 60;

    printf("rectangle a height: %d width: %d\n", a.height, a.width);
    printf("rectangle b height: %d width: %d\n", b.height, b.width);
    printf("rectangle c height: %d width: %d\n", c.height, c.width);
    printf("rectangle d height: %d width: %d\n", d.height, d.width);

    // rectangle a height: 10 width: 20
    // rectangle b height: 30 width: 40
    // rectangle c height: 50 width: 60
    // rectangle d height: 70 width: 80

    return 0;
}
