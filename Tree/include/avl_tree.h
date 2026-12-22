#ifndef AVL_TREE
#define AVL_TREE

#include "tree.h"

typedef struct avl_node_t {
    void* value;
    struct avl_node_t* left;
    struct avl_node_t* right;
    int height;
} avl_node_t;

typedef struct avl_tree_t {
    avl_node_t* root;
    compare_f cmp;
    free_f free;
} avl_tree_t;

void avl_tree_init(avl_tree_t* tree, compare_f cmp, free_f free);
void avl_tree_free(avl_tree_t* t);
void avl_tree_insert(avl_tree_t* t, void* value);
void avl_tree_delete(avl_tree_t* t, const void* target);
void avl_tree_inorder(const avl_tree_t* t, void (*callback)(void* n));

#endif