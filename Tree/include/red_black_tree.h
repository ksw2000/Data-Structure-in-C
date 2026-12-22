#ifndef RED_BLACK_TREE
#define RED_BLACK_TREE

#include "tree.h"

// This is an example for Red Black tree
// reference:
// https://josephjsf2.github.io/data/structure/and/algorithm/2020/04/28/red-black-tree-part-1.html

typedef enum { red, black } color_t;

typedef struct rb_node_t {
    void* value;
    struct rb_node_t* left;
    struct rb_node_t* right;
    struct rb_node_t* parent;
    color_t color;
} rb_node_t;

typedef struct rb_tree_t {
    rb_node_t* root;
    compare_f cmp;
    free_f free;
} rb_tree_t;

void rb_tree_init(rb_tree_t* tree, compare_f cmp, free_f free);
void rb_tree_insert(rb_tree_t* tree, void* value);
void rb_tree_inorder(rb_tree_t* n, void (*callback)(void*));
void rb_tree_free(rb_tree_t* tree);
#endif