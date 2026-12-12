#include <stdio.h>

int main() {
    int a[] = { 16, 47, 89, 42, 38 };
    for (int i = 0; i < 5; i++) {
        printf("%d\n", a[i]);
    };

    printf("%p\n", &a);
    printf("%p\n", &a[0]);

    printf("%zu\n", sizeof(a));
    printf("%zu\n", sizeof(a[0]));
    // 计算数组长度
    int len = sizeof(a) / sizeof(a[0]);
    printf("len is %d\n", len);
    
    int b = 5;
    printf("%zu\n", sizeof(b));
    printf("%zu\n", sizeof(int));
    printf("%zu\n", sizeof(3.14));

    // 指针
    int m; //声明整型变量
    int *p; //声明一个指针变量，该指针指向一个int类型值的内存地址
    m = 5;
    p = &m;
    
    



    return 0;
}

