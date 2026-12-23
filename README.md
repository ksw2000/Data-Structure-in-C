# Data Structure in C

![](./meme/data-structure-in-c-sakura-tomoyo.png)

### Catalog

+ [Pointer](./Pointer)
    + [01-address-and-dereference.c](./Pointer/01-address-and-dereference.c)
    + [02-modify-by-address.c](./Pointer/02-modify-by-address.c)
    + [03-point-to-dynamic-mem.c](./Pointer/03-point-to-dynamic-mem.c)
    + [Makefile](./Pointer/Makefile)
+ [String](./String)
    + [README.md](./String/README.md)
    + [sprintf.c](./String/sprintf.c)
    + [strlen.c](./String/strlen.c)
    + [strcmp.c](./String/strcmp.c)
    + [strcat.c](./String/strcat.c)
    + [strcpy.c](./String/strcpy.c)
    + [Makefile](./String/Makefile)
+ [Struct](./Struct)
    + [01-basic-struct.c](./Struct/01-basic-struct.c)
    + [02-global-struct.c](./Struct/02-global-struct.c)
    + [03-typedef-struct.c](./Struct/03-typedef-struct.c)
    + [04-struct-array.c](./Struct/04-struct-array.c)
    + [Makefile](./Struct/Makefile)
+ [Union](./Union)
    + [union.c](./Union/union.c)
    + [Makefile](./Union/Makefile)
+ [Enum](./Enum)
    + [enum.c](./Enum/enum.c)
    + [Makefile](./Enum/Makefile)
+ [Array](./Array)
    + [01-return-array.c](./Array/01-return-array.c)
    + [02-dynamic-2d-array.c](./Array/02-dynamic-2d-array.c)
    + [Makefile](./Array/Makefile)
+ [Stack](./Stack)
    + [01-by-static-array.c](./Stack/01-by-static-array.c)
    + [02-by-linked-list.c](./Stack/02-by-linked-list.c)
    + [03-by-dynamic-array.c](./Stack/03-by-dynamic-array.c)
    + [04-solve-maze.c](./Stack/04-solve-maze.c)
    + [05-postfix-expression.c](./Stack/05-postfix-expression.c)
    + [Makefile](./Stack/Makefile)
+ [Queue](./Queue)
    + [01-by-static-array.c](./Queue/01-by-static-array.c)
    + [02-circular.c](./Queue/02-circular.c)
    + [03-by-dynamic-array.c](./Queue/03-by-dynamic-array.c)
    + [04-by-linked-list.c](./Queue/04-by-linked-list.c)
    + [Makefile](./Queue/Makefile)
+ [Linked-List](./Linked-List)
    + [01-basic.c](./Linked-List/01-basic.c)
    + [02-custom-lib.c](./Linked-List/02-custom-lib.c)
    + [03-insert.c](./Linked-List/03-insert.c)
    + [04-delete.c](./Linked-List/04-delete.c)
    + [05-reverse.c](./Linked-List/05-reverse.c)
    + [06-concatenate.c](./Linked-List/06-concatenate.c)
    + [07-insert-front-circular.c](./Linked-List/07-insert-front-circular.c)
    + [08-length-circular.c](./Linked-List/08-length-circular.c)
    + [09-equivalence.c](./Linked-List/09-equivalence.c)
    + [Makefile](./Linked-List/Makefile)
+ [Tree](./Tree)
    + [binary-search-tree.c](./Tree/binary-search-tree.c)
    + [avl-tree.c](./Tree/avl-tree.c)
    + [red-black-tree.c](./Tree/red-black-tree.c)
    + [Makefile](./Tree/Makefile)
+ Heap
    + [01-simple-max-heap.c](./Heap/01-simple-max-heap.c)
    + [Makefile](./Heap/Makefile)
+ Sorting
    + [bubble-sort.c](./Sorting/bubble-sort.c)
    + [insertion-sort.c](./Sorting/insertion-sort.c)
    + [selection-sort.c](./Sorting/selection-sort.c)
    + [merge-sort.c](./Sorting/merge-sort.c)
    + [quick-sort.c](./Sorting/quick-sort.c)
    + [README.md](./Sorting/README.md)
    + [Makefile](./Sorting/Makefile)

## 如何執行

每個子資料夾內皆有 Makefile，只要切換到對應資料夾運行，`make all` 或 `make` 就可以編譯範例程式。範例程式會放在 `bin` 資料夾中。`make clean` 可以清空 `bin`

也可以使用 docker 建立執行環境

```sh
docker-compose up -d
```

## C 與 C++ 不同之處

說來話長，但首先我們必需知道 C 與 C++ 是兩個完全不同的語言。以常見的編譯器來說 C 語言使用 gcc 編譯，而 C++ 則使用 g++ 編譯，兩者是完全不同的編譯器。

不過，C 的語法在 C++ 幾乎都能使用，但並不是全部，比如在 C 語言中 `void*` 可以隱式轉換，而 C++ 不能。

在記憶體管理方面，C 語言必需自己負責管理記憶體而 C++ 提供 RAII（Resource Acquisition Is Initialization），將資源的取得與物件生命週期綁定。另外，C++ 支援物件導向、模版(template)、智慧指標(smart pointer)、等更複雜功能，且其標準函式庫比起 C 來的強大。由此可見，在學習 C++ 之前必需學習 C。

C

```c
int* arr = malloc(sizeof(int) * 10);
```

C++

```cpp
int* arr = (int*)malloc(sizeof(int) * 10)
```

## typedef 配合指標使用

假設有一個結構體叫做 tree

```c
struct t{
    int val;
    struct t* left;
    struct t* right;
};

typedef struct t tree;
```

此時，如果宣告 3 個變數 a, b, c

```c
tree* a,b,c;
```

```c
// 編譯器會解釋成：
struct tree* a, b, c;

// 其實也是這個意思:
struct tree *a, b, c;

// 只有 a 是指標變數，其他不是
```

其實這時你可以寫成這樣：

```c
tree *a,*b,*c;
// a,b,c 都是指標變數
```

但這樣有點複雜，這時如果把指標變數也 typedef 就不會出現這種問題：

```c
struct t{
    int val;
    struct t* left;
    struct t* right;
};

typedef struct t tree;
typedef struct t* treePointer;

treePointer a,b,c;
// a,b,c 都是指標變數
```


## 條件句可視為數值

考慮以下情況

```c
printf("%d", 10 > 9); // 1
printf("%d", 10 < 9); // 0
```

所以 if 是怎麼運作的呢？if 裡面放 `0` 就不做，放 `非0` 就做

```c
if(1){
    // 這會執行
}
if(-1){
    // 這也會執行
}
if(3){
    // 這也會執行
}
if(0){
    // 這裡不會執行
}

//------而一般常見的是長這樣------
if(8 > 9){
    // 這裡不會執行
}

// 你可以把剛剛的if看成這樣
if(0){

}

if(9 > 8){
    // 這裡會執行
}

// 你可以把剛剛的if看成這樣
if(1){

}
```

Example: 條件式可以當成函數回傳值

```c
int big(int a, int b){
    if(a > b){
        return 1;
    } else {
        return 0;
    }
}

// 可以改寫成
int big(int a, int b){
    return a > b;
}
```

Example: if 內不一定需要放條件式

```c
int* f;
// ...
if (f != NULL) {
    // TODO
}
// 可以直接改寫成
if (f) {
    // TODO
}
```

## 記憶體

本段參考自：[https://blog.gtwang.org/programming/memory-layout-of-c-program/](https://blog.gtwang.org/programming/memory-layout-of-c-program/)

<img src="https://blog.gtwang.org/programming/memory-layout-of-c-program/memory-layout-of-c-program-diagram-20170301.png" style="max-width:450px; width:100%;">

```c
#include <stdio.h>
const int global_x = 1;  // 儲存於 data 區段（唯讀區域）
int global_y = 1;        // 儲存於 data 區段（可讀寫區域）
int global_z;            // 儲存於 bss 區段
int main() {
  const static int x = 1; // 儲存於 data 區段（唯讀區域）
  static int y = 1;       // 儲存於 data 區段（可讀寫區域）
  static int z;           // 儲存於 bss 區段
  int w = 1;              // 儲存於 stack 區段

  // 儲存於 heap 區段
  char* buf = malloc(sizeof(char) * 100);
  // ...
  free(buf);

  return 0;
}
```

**malloc() & free() 說明**
+ malloc 與 free 底層是呼叫 system call 請 os 實作，因此比起其他靜態變數會多一些時間處理
+ 宣告了多少個 malloc 就要乎叫多少 free 來釋放他（只有 Heap 區的資料可以 free）

![real-men-manage-their-own-memory.jpeg](meme/real-men-manage-their-own-memory.jpeg)