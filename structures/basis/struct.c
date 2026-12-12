#include <stdio.h>
/* 结构体，类似于class类，去除方法部分的内容*/
struct point {
    /* data */
    int x;
    int y;
};
// 类型别名
typedef struct {
    /* data */
    int a;
    int b;
} ppoint;

int main() {
    // 结构体的初始化
    struct point p;
    // 结构体的调用
    p.x = 10;
    p.y = 15;
    printf("x=%d,y=%d\n", p.x, p.y);

    struct point *pp = &p;
    pp->x = 50;
    pp->y = 51;

    printf("x=%d,y=%d\n", p.x, p.y);
    printf("x=%d,y=%d\n", pp->x, pp->y);
    ppoint m;
    m.a = 8;
    m.b = 19;
    return 0;
}