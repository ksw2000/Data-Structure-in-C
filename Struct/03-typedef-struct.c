#include <stdio.h>

struct rectangle {
    int height;
    int width;
};

// typedef (A) (B)
// (A) 原先型態, 可以有空格
// (B) 別名, 不能有空格
typedef struct rectangle rect;

// 或者可以合起來寫，為 struct circle 新增別名為 circle
typedef struct circle {
    int radius;
} circle;

int main() {
    rect a = {
        .height = 10,
        .width = 20,
    };

    printf("rectangle a height: %d width: %d\n", a.height, a.width);
    // rectangle a height: 10 width: 20

    circle b = {30};
    printf("circle b's radius: %d\n", b.radius);
    // circle b's radius: 30

    return 0;
}
