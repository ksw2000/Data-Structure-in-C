// Given a set of elements and a collection of equivalence pairs, this program
// identifies and prints all equivalence classes.
//
// reference: Fundamentals of data structures in c 2nd edition p.177
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

int* to_heap(int x) {
    int* data = malloc(sizeof(int));
    if (!data) {
        fprintf(stderr, "to_heap error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
    *data = x;
    return data;
}

int node_to_int(const struct node* n) {
    int* data = n->data;
    return *data;
}

void list_print(const struct list* l) {
    for (const struct node* p = l->head; p; p = p->next) {
        printf("%d ", node_to_int(p));
    }
}

void concatenate(struct list* dest, struct list* src) {
    if (dest->tail) {
        dest->tail->next = src->head;
        dest->tail = src->tail;
    } else {
        dest->head = src->head;
        dest->tail = src->tail;
    }
    src->head = NULL;
    src->tail = NULL;
}

int main() {
    int n = 0;
    printf("Enter the size: ");
    int parsed = scanf("%d", &n);
    if (!parsed || !n) {
        fprintf(stderr, "unexpected input size\n");
        return EXIT_FAILURE;
    }

    bool* visited = malloc(n * sizeof(bool));
    struct list* seq = malloc(n * sizeof(struct list));
    // initialize visited and seq
    for (int i = 0; i < n; i++) {
        visited[i] = false;  // marked for not visited
        list_init(seq + i);  // initialize list
    }

    // phase 1: input the equivalence pairs
    do {
        int x = 0;
        int y = 0;
        printf("Enter a pair of number (-1 -1 to quit): ");
        int parsed = scanf("%d %d", &x, &y);
        if (parsed != 2) {
            fprintf(stderr, "unexpected input pair number\n");
            return EXIT_FAILURE;
        }
        // break if out of bound
        if (!(x >= 0 && x < n && y >= 0 && y < n)) {
            break;
        }

        // append y to seq[x], and append x to seq[y]
        list_append(&seq[x], to_heap(y));
        list_append(&seq[y], to_heap(x));
    } while (true);

    // print the structure currently (adjacency list)
    for (int i = 0; i < n; i++) {
        printf("seq[%d]: ", i);
        list_print(&seq[i]);
        printf("\n");
    }

    // phase 2: merge the equivalence classes:
    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            continue;
        }
        visited[i] = true;
        struct node* top = seq[i].head;
        for (; top; top = top->next) {
            int j = node_to_int(top);
            if (!visited[j]) {
                // merge
                concatenate(&seq[i], &seq[j]);
                visited[j] = true;
            }
        }
    }

    // phase3: print the list
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    for (int i = 0; i < n; i++) {
        if (!seq[i].head) {
            continue;
        }
        printf("New class: %2d ", i);
        visited[i] = true;
        for (struct node* p = seq[i].head; p; p = p->next) {
            int val = node_to_int(p);
            if (!visited[val]) {
                printf("%d ", val);
                visited[val] = true;
            }
        }
        printf("\n");
    }

    // free the node in list
    for (int i = 0; i < n; i++) {
        for (struct node* p = seq[i].head; p; p = p->next) {
            free(p->data);
        }
        list_free(&seq[i]);
    }
    free(seq);
    free(visited);

    return 0;
}

// Example:
// 6
// 0 1
// 1 3
// 3 5
// 2 4
// -1 -1

// seq[0]: 1
// seq[1]: 0 3
// seq[2]: 4
// seq[3]: 1 5
// seq[4]: 2
// seq[5]: 3
// New class:  0 1 3 5
// New class:  2 4

// merge phase: step 1 look at 1, merge seq[1]
//
// seq[0]: 1 0 3
//         ^
// seq[1]:
// seq[2]: 4
// seq[3]: 1 5
// seq[4]: 2
// seq[5]: 3

// merge phase: step 2 look at 0, visited[0] is true, skip
//
// seq[0]: 1 0 3
//           ^
// seq[1]:
// seq[2]: 4
// seq[3]: 1 5
// seq[4]: 2
// seq[5]: 3

// merge phase: step 3 look at 3, merge seq[3]
//
// seq[0]: 1 0 3 1 5
//             ^
// seq[1]:
// seq[2]: 4
// seq[3]:
// seq[4]: 2
// seq[5]: 3

// merge phase: step 4 look at 1, visited[0] is true, skip
//
// seq[0]: 1 0 3 1 5
//               ^
// seq[1]:
// seq[2]: 4
// seq[3]:
// seq[4]: 2
// seq[5]: 3

// merge phase: step 5 look at 5, merge seq[5]
//
// seq[0]: 1 0 3 1 5 3
//                 ^
// seq[1]:
// seq[2]: 4
// seq[3]:
// seq[4]: 2
// seq[5]:

// merge phase: step 6 look at 3, visited[3] is true, skip
//
// seq[0]: 1 0 3 1 5 3
//                   ^
// seq[1]:
// seq[2]: 4
// seq[3]:
// seq[4]: 2
// seq[5]:

// merge phase: step 7 look at 4, merge seq[4]
//
// seq[0]: 1 0 3 1 5 3
// seq[1]:
// seq[2]: 4 2
//         ^
// seq[3]:
// seq[4]:
// seq[5]:

// final status
//
// seq[0]: 1 0 3 1 5 3
// seq[1]:
// seq[2]: 4 2
// seq[3]:
// seq[4]:
// seq[5]: