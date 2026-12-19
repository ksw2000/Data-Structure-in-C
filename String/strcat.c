#include <stdio.h>
#include <string.h>

int main() {
    char dest[16] = "hello ";
    char src[] = "world";

    strcat(dest, src);
    printf("%s\n", dest);
    // hello world

    // 也可以由一個字元指標去接收
    char dest2[32] = "是在";
    const char* result = strcat(dest2, dest);
    printf("%s\n", result);
    // 是在hello world

    return 0;
}
