// 04-solve-maze solves the maze problem by using stack, i.e. DFS search
//
// 在迷宮中找出一條可以走的路 0 代表路可行走，1 代表障礙物不可行走
//
//  -> 0 0 0 0 0 0
//     1 1 1 0 1 1
//     1 0 0 0 0 1
//     0 1 1 1 1 1
//     1 0 0 0 0 1
//     1 1 1 1 1 0
//     1 0 0 0 0 1
//     0 1 1 1 1 1
//     1 0 0 0 0 0 ->
//
//  STEP1: 將起始點加入堆疊
//  STEP2: 分別尋找八個方向「上、上右、右、右下、下、左下、左、左上」
//         只要找到其中一個方向不超出邊界且未走訪過且標記為 0
//         就將其加入加入堆疊， 並且記錄已走訪避免重複走
//         若無路可走則退回上一步
//  STEP3: 若走到終點，代表存在路徑，
//         若一路退回直到堆疊清空則代表無路可走

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct pos {
    int row;
    int col;
} pos;

pos direction_list[] = {
    {-1, 0},  // ↑
    {-1, 1},  // ↗
    {0, 1},   // →
    {1, 1},   // ↘
    {1, 0},   // ↓
    {1, -1},  // ↙
    {0, -1},  // ←
    {-1, -1}  // ↖
};
const int directions = 8;

typedef struct stack {
    pos* list;
    int cap;
    int len;
} stack;

void stack_init(stack* s);
void stack_push(stack* s, pos val);
pos stack_pop(stack* s);
void stack_free(stack* s);
bool stack_empty(stack* s);
pos* stack_top(stack* s);

// load_maze loads maze from file and returns the 2d array with rows and cols
int** load_maze(FILE* f, int* rows, int* cols);
void print_maze(int** maze, int rows, int cols);
// free the maze by given pointer to the maze and its rows
void free_maze(int** maze, int rows);

bool solve(int** maze, int rows, int cols) {
    if (rows == 0 || cols == 0 || maze[0][0] == 1 ||
        maze[rows - 1][cols - 1] == 1) {
        return false;
    }
    stack record;
    stack_init(&record);
    pos start = {.row = 0, .col = 0};
    bool* visited = calloc(rows * cols, sizeof(bool));
    visited[0] = true;
    stack_push(&record, start);
    while (!stack_empty(&record)) {
        pos* current = stack_top(&record);
        if (current->row == rows - 1 && current->col == cols - 1) {
            stack_free(&record);
            free(visited);
            return true;
        }
        // go to next direction
        bool found_next = false;
        for (int dir = 0; dir < directions; dir++) {
            pos next_offset = direction_list[dir];
            int next_row = current->row + next_offset.row;
            int next_col = current->col + next_offset.col;
            if (next_row >= 0 && next_row < rows && next_col >= 0 &&
                next_col < cols && maze[next_row][next_col] == 0 &&
                !visited[next_row * cols + next_col]) {
                visited[next_row * cols + next_col] = true;
                found_next = true;
                stack_push(&record, (pos){
                                        .row = next_row,
                                        .col = next_col,
                                    });
                break;
            }
        }
        if (!found_next) {
            stack_pop(&record);
        }
    }
    stack_free(&record);
    free(visited);
    return false;
}

int main() {
    char* file_list[] = {
        "maze/maze_1.txt",  // true
        "maze/maze_2.txt",  // true
        "maze/maze_3.txt",  // false
        "maze/maze_4.txt",  // false
    };
    int files = sizeof(file_list) / sizeof(file_list[0]);
    for (int i = 0; i < files; i++) {
        FILE* f = fopen(file_list[i], "r");
        if (!f) {
            printf("can not open file: %s\n", file_list[i]);
            continue;
        }
        int rows = 0;
        int cols = 0;
        int** maze = load_maze(f, &rows, &cols);
        printf("solve %s\n\n", file_list[i]);
        print_maze(maze, rows, cols);
        bool found_path = solve(maze, rows, cols);
        printf("[%s]\n\n", found_path ? "found path" : "no path");
        free_maze(maze, rows);
        fclose(f);
    }
}

void stack_init(stack* s) {
    int cap = 8;
    s->list = calloc(cap, sizeof(pos));
    if (!s->list) {
        fprintf(stderr, "stack_init error: malloc failed\n");
        exit(EXIT_FAILURE);
    }
    s->cap = 8;
    s->len = 0;
}

void stack_push(stack* s, pos val) {
    if (s->len == s->cap) {
        // enlarge the underlying list
        pos* new_list = realloc(s->list, s->cap * 2 * sizeof(pos));
        if (!new_list) {
            fprintf(stderr, "stack_push error: allocate new memory failed\n");
            exit(EXIT_FAILURE);
        }
        s->list = new_list;
        s->cap = s->cap * 2;
    }
    s->list[s->len++] = val;
}

pos stack_pop(stack* s) {
    if (s->len == 0) {
        fprintf(stderr, "stack_pop error: stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return s->list[--s->len];
}

void stack_free(stack* s) {
    free(s->list);
    s->len = 0;
    s->cap = 0;
}

bool stack_empty(stack* s) {
    return s->len == 0;
}
pos* stack_top(stack* s) {
    return &s->list[s->len - 1];
}

// load_maze loads maze from file and returns the 2d array with rows and cols
int** load_maze(FILE* f, int* rows, int* cols) {
    fscanf(f, "%d %d", rows, cols);
    int** maze = calloc(*rows, sizeof(int*));
    if (!maze) {
        fprintf(stderr, "load_maze error: calloc failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < *rows; i++) {
        maze[i] = calloc(*cols, sizeof(int));
        if (!maze[i]) {
            fprintf(stderr, "load_maze error: calloc failed\n");
            exit(EXIT_FAILURE);
        }
        for (int j = 0; j < *cols; j++) {
            fscanf(f, "%d", &maze[i][j]);
        }
    }
    return maze;
}

void print_maze(int** maze, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void free_maze(int** maze, int rows) {
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);
}