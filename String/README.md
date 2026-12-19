# 常用 string 操作函式
在資料結構的課堂上可能會需要用到一些字串的操作。在操作字串時雖然可以土法鍊鋼寫函式，但使用函式庫會方便許多，以下提到的函數除了 sprintf 以外都需要引用 `string.h`

## sprintf: prints to string 輸出到字串

sprintf() 雖然效能差但非常實用，他與 printf 類似，只是 pritf 是將字串輸出到標準輸出，而 sprintf 則是輸出到字串。另外要注意 sprintf 中的 dest 必需足夠大，否則記憶體會出錯。每個字串結尾都含有零值 eos (end of string)，該值會占用記憶體。未必免出錯 c 語言也提供 snprintf 來限制最大拼接長度。

```c
#include<stdio.h>
int sprintf(char* dest, const char* format, ...)
```


## strcmp: string comparison 比較兩字串
```c
#include<string.h>
int strcmp(const char* str1, const char* str2)
/*
如果返回值 = 0，則表明str1 等於 str2
如果返回值 < 0，則表明str1 小於 str2
如果返回值 > 0，則表明str2 小於 str1
這裡指的小於是由左至右比較 ASCII 值，另外回傳的確切值，由不同編譯器決定，一般是 1 或 -1
*/
```

我們通常會用 strcmp 來比較兩字串是否相符

```c
#include<string.h>
if (!strcmp(str,"student")) {
    // when str is equal to "student"
    // TODO
}
```

## strlen: string length 字串長度
```c
printf("%d ", strlen("abc"));
// 3
```

非 ASCII 字元會根據編碼占用不同長度的 bytes, `strlen` 會計算其實際使用的 byte 數量而不是人類習慣的「字」。另外，在 C 語言中，每個字串結尾實際含有一個零值 eos (end of string)，eos 不包含在 strlen 的計算中，但 eos 是必需占用記憶體的。 也因此 `"abc"` 實際至少需要 `char[4]` 來儲存。

## strcat: string concatenation 字串拼接
將一個字串拼接到另一個字串的後面
```c
char* strcat(char* dest, const char* src)
```

把 src 加在 dest 後面，並回傳拼完的字串，但其實 dest 就是拼接完的結果，所以一般不用特別再宣告新的變數去接回傳值。另外要注意 strcat 中的 dest 必需足夠大，否則記憶體會出錯。每個字串結尾都含有零值 eos (end of string)，該值會占用記憶體。未必免出錯 c 語言也提供 strncat 來限制最大拼接長度。

## strcpy: string copy 字串複製

將 `src` 複製到另一個字串 `dest` 並回傳 `dest` 的指標。另外要注意 strcpy 中的 dest 必需足夠大，否則記憶體會出錯。每個字串結尾都含有零值 eos (end of string)，該值會占用記憶體。未必免出錯 c 語言也提供 strncpy 來限制最大拼接長度。

```c
char* strcpy(char* dest, const char* src)
```