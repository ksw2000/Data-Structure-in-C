#ifndef TREE_H
#define TREE_H
// User-defined compare function.
// It returns 0 if e1 is equal to e2,
// negative if e1 is less than e2,
// or positive if e1 is greater than e2.
typedef int (*compare_f)(const void* e1, const void* e2);

// User-provided destructor to release a stored element.
// Pass NULL (or a no-op function) if elements are not heap-allocated
// or their lifetime is managed outside the tree.
typedef void (*free_f)(void* e);
#endif