#include "binary_search_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// build an empty binary tree
void tree_init(tree_t* t, compare_f cmp, free_f free) {
    t->root = NULL;
    t->cmp = cmp;
    t->free = free;
}

void tree_insert(tree_t* t, void* value) {
    // create new node
    node_t* node = calloc(1, sizeof(node_t));
    if (!node) {
        fprintf(stderr, "tree_add error: calloc failed\n");
        exit(EXIT_FAILURE);
    }
    node->value = value;

    // `parent` is the pointer of the `left` or `right`
    // in the parent node of the new node
    // i.e. the pointer of the pointer that points to `current`
    //
    // for example
    //          parent
    //             |
    //        +----+----+
    //        |         |
    //      left       right
    //       |
    //   +---+
    //   |
    // new node (NULL)
    //
    // current ==  node (NULL before added)
    // parent  ==  &left
    // *parent ==  current

    node_t** parent = &t->root;
    node_t* current = t->root;

    while (current) {
        // if new node is smaller than current node
        // set `parent` to the pointer of the left of current
        parent = t->cmp(value, current->value) < 0 ? &current->left
                                                   : &current->right;
        current = *parent;
    }

    *parent = node;
}

void tree_delete(tree_t* t, void* target) {
    // find the node should be deleted and
    // the pointer of the pointer points to it

    node_t** parent = &t->root;
    node_t* current = t->root;

    while (current && t->cmp(target, current->value)) {
        parent = t->cmp(target, current->value) < 0 ? &current->left
                                                    : &current->right;
        current = *parent;
    }

    // if not found
    if (!current) {
        fprintf(stderr, "tree_delete error: target node is not in tree\n");
        exit(EXIT_FAILURE);
    }

    t->free(current->value);

    if (!current->right || !current->left) {
        *parent = (current->left) ? current->left : current->right;

        free(current);
    } else {
        // find successor: the smallest value in right subtree
        // successor_parent is the pointer of the pointer that points to
        // `successor`

        node_t** successor_parent = &current->right;
        node_t* successor = current->right;
        for (; successor->left; successor = *successor_parent) {
            successor_parent = &successor->left;
        }

        // replace current node to successor node
        current->value = successor->value;
        // connect the successor's parent to the successor's right subtree
        *successor_parent = successor->right;

        free(successor);
    }
}

static void node_inorder(node_t* n, void (*callback)(void*)) {
    if (n) {
        node_inorder(n->left, callback);
        if (callback) {
            callback(n->value);
        }
        node_inorder(n->right, callback);
    }
}

void tree_inorder(tree_t* tree, void (*callback)(void*)) {
    if (tree) {
        node_inorder(tree->root, callback);
    }
}

static void node_free(node_t* n, free_f f) {
    node_t* left = NULL;
    node_t* right = NULL;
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

void tree_free(tree_t* t) {
    if (t) {
        node_free(t->root, t->free);
        t->root = NULL;
        t->cmp = NULL;
        t->free = NULL;
    }
}