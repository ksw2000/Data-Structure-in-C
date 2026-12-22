#include "avl_tree.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void avl_tree_init(avl_tree_t* tree, compare_f cmp, free_f free) {
    assert(tree);
    tree->root = NULL;
    tree->cmp = cmp;
    tree->free = free;
}

static inline void node_free(avl_node_t* n, free_f f) {
    avl_node_t* left = NULL;
    avl_node_t* right = NULL;
    if (n) {
        left = n->left;
        right = n->right;
        f(n->value);
        free(n);
    }
    if (left) {
        node_free(left, f);
    }
    if (right) {
        node_free(right, f);
    }
}

void avl_tree_free(avl_tree_t* t) {
    if (t) {
        node_free(t->root, t->free);
        t->cmp = NULL;
        t->free = NULL;
        t->root = NULL;
    }
}

static inline int node_height(const avl_node_t* n) {
    return !n ? -1 : n->height;
}

static inline int max(int a, int b) {
    return a > b ? a : b;
}

static inline void node_update_height(avl_node_t* n) {
    if (n) {
        n->height = max(node_height(n->left), node_height(n->right)) + 1;
    }
}

static inline int node_balance_factor(avl_node_t* n) {
    return !n ? 0 : node_height(n->left) - node_height(n->right);
}

// rotates the root of subtree and returns new root
static inline avl_node_t* node_left_rotate(avl_node_t* root) {
    if (!root) {
        return root;
    }
    avl_node_t* new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;
    node_update_height(root);
    node_update_height(new_root);
    return new_root;
}

// rotates the root of subtree and returns new root
static inline avl_node_t* node_right_rotate(avl_node_t* root) {
    if (!root) {
        return root;
    }
    avl_node_t* new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    node_update_height(root);
    node_update_height(new_root);
    return new_root;
}

// node_balance balances the node and return new root
static inline avl_node_t* node_balance(avl_node_t* root) {
    if (!root) {
        return root;
    }
    int factor = node_balance_factor(root);
    // >1 means left over than right
    // <-1 means right over then left
    if (factor > 1) {
        if (node_height(root->left->left) > node_height(root->left->right)) {
            // LL type
            return node_right_rotate(root);
        } else {
            // LR type
            root->left = node_left_rotate(root->left);
            return node_right_rotate(root);
        }
    } else if (factor < -1) {
        if (node_height(root->right->right) > node_height(root->right->left)) {
            // RR type
            return node_left_rotate(root);
        } else {
            // RL type
            root->right = node_right_rotate(root->right);
            return node_left_rotate(root);
        }
    }
    return root;
}

static inline avl_node_t* node_insert(avl_node_t* root,
                                      void* value,
                                      compare_f cmp) {
    if (!root) {
        avl_node_t* n = malloc(sizeof(avl_node_t));
        if (!n) {
            fprintf(stderr, "node_insert error: malloc failed\n");
            exit(EXIT_FAILURE);
        }
        n->height = 0;
        n->left = NULL;
        n->right = NULL;
        n->value = value;
        return n;
    }

    if (cmp(root->value, value) > 0) {
        root->left = node_insert(root->left, value, cmp);
    } else {
        root->right = node_insert(root->right, value, cmp);
    }
    node_update_height(root);
    return node_balance(root);
}

void avl_tree_insert(avl_tree_t* t, void* value) {
    assert(t);
    t->root = node_insert(t->root, value, t->cmp);
}

static inline avl_node_t* node_max_node(avl_node_t* root) {
    avl_node_t* max = root;
    while (root) {
        max = root;
        root = root->right;
    }
    return max;
}

static inline avl_node_t* node_delete(avl_node_t* root,
                                      const void* target,
                                      compare_f cmp,
                                      free_f f) {
    if (!root) {
        return NULL;
    }
    if (cmp(root->value, target) > 0) {
        root->left = node_delete(root->left, target, cmp, f);
    } else if (cmp(root->value, target) < 0) {
        root->right = node_delete(root->right, target, cmp, f);
    } else {
        if (!root->left && !root->right) {
            f(root->value);
            free(root);
            return NULL;
        }
        if (root->left && !root->right) {
            avl_node_t* left = root->left;
            f(root->value);
            free(root);
            return left;
        }
        if (!root->left && root->right) {
            avl_node_t* right = root->right;
            f(root->value);
            free(root);
            return right;
        }
        avl_node_t* left_max = node_max_node(root->left);

        // swap value
        void* tmp = root->value;
        root->value = left_max->value;
        left_max->value = tmp;

        root->left = node_delete(root->left, target, cmp, f);
    }

    node_update_height(root);
    return node_balance(root);
}

void avl_tree_delete(avl_tree_t* t, const void* target) {
    assert(t);
    t->root = node_delete(t->root, target, t->cmp, t->free);
}

static inline void node_inorder(const avl_node_t* n,
                                void (*callback)(void* n)) {
    if (n) {
        node_inorder(n->left, callback);
        if (callback) {
            callback(n->value);
        }
        node_inorder(n->right, callback);
    }
}

void avl_tree_inorder(const avl_tree_t* t, void (*callback)(void* n)) {
    assert(t);
    node_inorder(t->root, callback);
}