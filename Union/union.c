#include <stdio.h>

// union 跟 struct 很像
// 主要的區別在 union 內的成員只能選一個
// union 的大小由最大的欄位所決定
// 可參考 http://
// gundambox.github.io/2015/10/30/C%E8%AA%9E%E8%A8%80-struct%E3%80%81union%E3%80%81enum/

union u {
    char c;
    int n;
    float f;
};

int main() {
    union u foo;

    foo.c = 'c';
    printf("foo.c: %c\n", foo.c);
    printf("foo.n: %d\n", foo.n);  // 殘值
    printf("foo.f: %e\n", foo.f);  // 殘值
    // foo.c: c
    // foo.n: 99
    // foo.f: 1.387285e-43

    printf("---------\n");

    foo.n = 87;
    printf("foo.c: %c\n", foo.c);  // 殘值
    printf("foo.n: %d\n", foo.n);
    printf("foo.f: %e\n", foo.f);  // 殘值
    // foo.c: W
    // foo.n: 87
    // foo.f: 1.219130e-43

    printf("---------\n");

    foo.f = 6.626e-34;
    printf("foo.c: %c\n", foo.c);  // 殘值
    printf("foo.n: %d\n", foo.n);  // 殘值
    printf("foo.f: %e\n", foo.f);
    // foo.c: �
    // foo.n: 140259270
    // foo.f: 6.626000e-34

    return 0;
}
