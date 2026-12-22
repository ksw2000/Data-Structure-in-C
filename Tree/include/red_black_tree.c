// This is an example for Red Black tree
// 2021/11/29
// reference:
// https://josephjsf2.github.io/data/structure/and/algorithm/2020/04/28/red-black-tree-part-1.html

#include "red_black_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rb_tree_init(rb_tree_t* tree, compare_f cmp, free_f free) {
    tree->root = NULL;
    tree->cmp = cmp;
    tree->free = free;
}

// ...N    ..L.
// .L.. => ...N
// ...R    ..R.

// N = node
// L = tmpLeft
// R = tmpLeftRight

static void node_right_rotation(rb_tree_t* tree, rb_node_t* node) {
    rb_node_t* tmpLeftRight = (node->left) ? node->left->right : node->left;
    rb_node_t* tmpLeft = node->left;
    node->left = tmpLeftRight;
    if (tmpLeftRight) {
        tmpLeftRight->parent = node;
    }

    if (!node->parent) {
        tree->root = tmpLeft;
    } else if (node->parent->left == node) {
        node->parent->left = tmpLeft;
    } else {
        node->parent->right = tmpLeft;
    }
    tmpLeft->parent = node->parent;
    tmpLeft->right = node;
    node->parent = tmpLeft;
}

// .N..    ..R.
// ..R. => .N..
// .L..    ..L.

// N = node
// L = tmpLeft
// R = tmpLeftRight
static void node_left_rotation(rb_tree_t* tree, rb_node_t* node) {
    rb_node_t* tmpRightLeft = (node->right) ? node->right->left : node->right;
    rb_node_t* tmpRight = node->right;
    node->right = tmpRightLeft;
    if (tmpRightLeft) {
        tmpRightLeft->parent = node;
    }

    if (!node->parent) {
        tree->root = tmpRight;
    } else if (node->parent->right == node) {
        node->parent->right = tmpRight;
    } else {
        node->parent->left = tmpRight;
    }

    tmpRight->parent = node->parent;
    tmpRight->left = node;
    node->parent = tmpRight;
}

void rb_tree_insert(rb_tree_t* tree, void* value) {
    rb_node_t* x = malloc(sizeof(rb_node_t));
    x->value = value;
    x->left = NULL;
    x->right = NULL;
    x->parent = NULL;
    x->color = red;

    if (tree->root) {
        rb_node_t* current = NULL;
        rb_node_t* previous = NULL;
        // find x's parent
        for (current = tree->root; current;) {
            previous = current;
            if (tree->cmp(value, current->value) < 0) {
                current = current->left;
            } else if (tree->cmp(value, current->value) > 0){
                current = current->right;
            }
        }
        // insert node `x` at the appropriate position
        if (previous && tree->cmp(value, previous->value) < 0) {
            previous->left = x;
        } else {
            previous->right = x;
        }
        x->parent = previous;

        // check if the tree violate the rule of RBTree

        // case1: uncle is red => re-mark the color of nodes
        //          1. The color of x's uncle and x's parent should be set to
        //          black
        //          2. x->parent->parent->color = red
        // case2: uncle is black and x is L-R
        //          1. left rotation(x->parent)
        //          2. do case3
        //        uncle is black and x is R-L
        //          1. right rotation(x->parent)
        //          2. do case3
        // case3: uncle is black and x is L-L
        //          1. x->parent->parent->color = red
        //          2. x->parent->color = black
        //          3. right rotation(x->parent->parent)
        //        uncle is black and x is R-R
        //          1. x->parent->parent->color = red
        //          2. x->parent->color = black
        //          3. left rotation(x->parent->parent)
        while (x != tree->root && x->parent && x->parent->color == red) {
            rb_node_t* parent = x->parent;
            rb_node_t* grandParent = (parent) ? x->parent->parent : NULL;
            rb_node_t* uncle = NULL;

            if (grandParent && parent == grandParent->left) {
                uncle = grandParent->right;
                // case 1
                if (uncle && uncle->color == red) {
                    uncle->color = black;
                    parent->color = black;
                    grandParent->color = red;
                    // now focus on grandparent node
                    x = grandParent;
                } else {
                    // case 2 L-R
                    if (x == parent->right) {
                        node_left_rotation(tree, x->parent);
                        // continue handle as case3
                        parent = x;
                        x = parent->parent;
                    }
                    // case 3 L-L
                    grandParent->color = red;
                    parent->color = black;
                    node_right_rotation(tree, grandParent);
                }
            } else if (grandParent) {
                uncle = grandParent->left;
                // case 1
                if (uncle && uncle->color == red) {
                    uncle->color = black;
                    parent->color = black;
                    grandParent->color = red;
                    // now focus on grandparent node
                    x = grandParent;
                } else {
                    // case 2 R-L
                    if (x == parent->left) {
                        node_right_rotation(tree, x->parent);
                        // continue handle as case3
                        parent = x;
                        x = parent->parent;
                    }
                    // case 3 R-R
                    grandParent->color = red;
                    parent->color = black;
                    node_left_rotation(tree, grandParent);
                }
            }
        }
    } else {
        tree->root = x;
    }
    tree->root->color = black;
}

static void node_inorder(rb_node_t* n, void (*callback)(void*)) {
    if (n) {
        node_inorder(n->left, callback);
        if (callback) {
            callback(n->value);
        }
        node_inorder(n->right, callback);
    }
}

void rb_tree_inorder(rb_tree_t* tree, void (*callback)(void*)) {
    if (tree) {
        node_inorder(tree->root, callback);
    }
}

static void node_free(rb_node_t* root, free_f f) {
    rb_node_t* left = NULL;
    rb_node_t* right = NULL;
    if (root) {
        left = root->left;
        right = root->right;
        f(root->value);
        free(root);
    }
    if (left) {
        node_free(left, f);
    }
    if (right) {
        node_free(right, f);
    }
}

void rb_tree_free(rb_tree_t* tree) {
    if (tree) {
        node_free(tree->root, tree->free);
        tree->root = NULL;
        tree->cmp = NULL;
        tree->free = NULL;
    }
}