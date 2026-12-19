#include <stdio.h>

int main() {
    char str1[] = "hello ";
    char str2[] = "world";
    char result[32];
    sprintf(result, "%s%s", str1, str2);
    printf("%s\n", result);
    // hello world

    char str_ori[] = "data structure";
    char str_copy[32];
    sprintf(str_copy, "%s", str_ori);
    printf("%s\n", str_copy);
    // data structure

    int a = 10;
    char b = 'A';
    float c = 9.487;
    char d[32];
    sprintf(d, "%d %c %.3f", a, b, c);
    printf("%s\n", d);
    // 10 A 9.487

    return 0;
}
