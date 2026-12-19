#include <stdio.h>
#include <string.h>

int main() {
    printf("%d ", strcmp("sss", "ttt"));
    printf("%d ", strcmp("ttt", "ttt"));
    printf("%d\n", strcmp("ttt", "sss"));
    // -1 0 1
    return 0;
}
