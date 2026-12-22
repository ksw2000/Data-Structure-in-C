#ifndef BINARY_SEARCH_TREE
#define BINARY_SEARCH_TREE

#include "tree.h"

typedef struct node_t {
    void* value;
    struct node_t* left;
    struct node_t* right;
} node_t;

typedef struct tree_t {
    node_t* root;
    compare_f cmp;
    free_f free;
} tree_t;

void tree_init(tree_t* t, compare_f cmp, free_f free);
void tree_insert(tree_t* t, void* value);
void tree_delete(tree_t* t, void* target);
void tree_inorder(tree_t* n, void (*callback)(void*));
void tree_free(tree_t* t);

#endif