#include <stdio.h>
#include <string.h>

#include "avl_tree.h"

typedef struct person {
    char name[128];
    int tall;
} person;

int person_compare(const void* p1, const void* p2) {
    const person* e1 = p1;
    const person* e2 = p2;
    if (e1->tall != e2->tall) {
        return e1->tall - e2->tall;
    }
    return strcmp(e1->name, e2->name);
}

void person_free(void*) {
    return;
}

void person_print(void* p) {
    person* e = p;
    printf("(%s %d) ", e->name, e->tall);
}

int main() {
    struct person list[] = {
        {"Hanamaru", 152}, {"Rina", 149},   {"Nico", 154},    {"Hanayo", 156},
        {"Kanata", 158},   {"Maki", 161},   {"Chisato", 155}, {"Karin", 167},
        {"Kotori", 159},   {"Honoka", 157}, {"Riko", 160},    {"Eli", 162},
        {"Mari", 163},
    };
    int list_len = sizeof(list) / sizeof(list[0]);
    avl_tree_t tree;
    avl_tree_init(&tree, person_compare, person_free);
    for (int i = 0; i < list_len; i++) {
        avl_tree_insert(&tree, &list[i]);
    }
    avl_tree_inorder(&tree, person_print);
    printf("\n\n");

    // (Chisato 155) (Eli 162) (Rina 149) (Hanamaru 152) (Hanayo 156)
    // (Honoka 157) (Kanata 158) (Kotori 159) (Karin 167) (Maki 161) (Mari 163)
    // (Nico 154) (Riko 160)

    // Delete
    for (int i = 0; i < list_len / 2; i++) {
        printf("delete %s\n", list[i].name);
        avl_tree_delete(&tree, &list[i]);
        avl_tree_inorder(&tree, person_print);
        printf("\n\n");
    }

    // delete Hanamaru
    // (Rina 149) (Nico 154) (Chisato 155) (Hanayo 156) (Honoka 157)
    // (Kanata 158) (Kotori 159) (Riko 160) (Maki 161) (Eli 162) (Mari 163)
    // (Karin 167)

    // delete Rina
    // (Nico 154) (Chisato 155) (Hanayo 156) (Honoka 157) (Kanata 158)
    // (Kotori 159) (Riko 160) (Maki 161) (Eli 162) (Mari 163) (Karin 167)

    // delete Nico
    // (Chisato 155) (Hanayo 156) (Honoka 157) (Kanata 158) (Kotori 159)
    // (Riko 160) (Maki 161) (Eli 162) (Mari 163) (Karin 167)

    // delete Hanayo
    // (Chisato 155) (Honoka 157) (Kanata 158) (Kotori 159) (Riko 160)
    // (Maki 161) (Eli 162) (Mari 163) (Karin 167)

    // delete Kanata
    // (Chisato 155) (Honoka 157) (Kotori 159) (Riko 160) (Maki 161) (Eli 162)
    // (Mari 163) (Karin 167)

    // delete Maki
    // (Chisato 155) (Honoka 157) (Kotori 159) (Riko 160) (Eli 162) (Mari 163)
    // (Karin 167)

    avl_tree_free(&tree);

    return 0;
}