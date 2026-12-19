#include <stdio.h>
#include <string.h>

int main() {
    char str1[] = "劇薬中毒";
    char str2[64];
    strcpy(str2, str1);
    printf("str1 = %s\n", str1);
    printf("str2 = %s\n", str2);

    // str1 = 劇薬中毒
    // str2 = 劇薬中毒

    return 0;
}
