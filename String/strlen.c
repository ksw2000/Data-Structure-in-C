#include <stdio.h>
#include <string.h>

int main() {
    printf("strlen(\"abc\"): %zu\n", strlen("abc"));
    // strlen("abc"): 3

    char str[] = "劇薬中毒";
    printf("%s => ", str);
    for (char* c = str; *c; c++) {
        printf("%u ", (unsigned char)(*c));
    }
    printf("\n");
    printf("strlen: %zu\n", strlen(str));

    // output in utf-8:
    // 劇薬中毒 => 229 138 135 232 150 172 228 184 173 230 175 146
    // strlen: 12

    return 0;
}
