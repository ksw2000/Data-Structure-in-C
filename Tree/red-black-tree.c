// This is an example for Red Black tree
// 2021/11/29
// reference:
// https://josephjsf2.github.io/data/structure/and/algorithm/2020/04/28/red-black-tree-part-1.html

#include <stdio.h>
#include "red_black_tree.h"

struct number {
    int val;
};

int number_cmp(const void* e1, const void* e2) {
    const struct number* n1 = e1;
    const struct number* n2 = e2;
    return n1->val - n2->val;
}

void number_free(void*) {
    return;
}

void number_print(void* e) {
    if (e) {
        const struct number* n = e;
        printf("(%d) ", n->val);
    }
}
int main() {
    // Prepare data
    struct number list[] = {{10}, {20}, {30}, {40}, {50}, {60}, {70}, {80}};
    int list_len = sizeof(list) / sizeof(list[0]);

    rb_tree_t tree;
    rb_tree_init(&tree, number_cmp, number_free);

    for (int i = 0; i < list_len; i++) {
        rb_tree_insert(&tree, &list[i]);
    }

    rb_tree_inorder(&tree, number_print);
    printf("\n\n");

    rb_tree_free(&tree);

    return 0;
}