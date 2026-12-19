#include <stdio.h>

typedef struct rectangle {
    int height;
    int width;
} rectangle;

int sum_of_area(rectangle* array, int length) {
    int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += array[i].height * array[i].width;
    }
    return sum;
}

int main() {
    rectangle list[3] = {
        {10, 20},  // 200
        {20, 40},  // 800
        {50, 60},  // 3,000
    };

    printf("The sum of array in list: %d\n", sum_of_area(list, 3));
    // The sum of array in list: 4000

    return 0;
}
