#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*动态内存分配

    步骤：
    1. 使用malloc函数分配内存
    void *malloc(size_t)
    如果成功，会返回从堆内存上分配的内存指针
    如果失败，会返回空指针
    2. 使用分配的内存
    3. 使用free函数释放内存
*/
typedef struct {
    int x;
    int y;
} po;
int main(int argc, char const *argv[]) {
    int *p;
    p = (int*)malloc(sizeof(int));
    *p = 15;
    printf("%d\n", *p);
    free(p);

    char *s;
    s = (char*)malloc(10);
    strcpy(s, "Hello");
    printf("%s\n",s);
    free(s);

    int *arr = (int*)malloc(5 * sizeof(int));
    for (int i =0;i<5;i++){
        arr[i]=0;
    }

    for (int i = 0; i<5; i++) {
        printf("%d\n", arr[i]);
    }
    free(arr);

    po *k;
    k = (po*)malloc(sizeof(po));
    k -> x = 5;
    k -> y = 10;
    printf("%d\n", k->x);
    printf("%d\n", k->y);

    return 0;
}
