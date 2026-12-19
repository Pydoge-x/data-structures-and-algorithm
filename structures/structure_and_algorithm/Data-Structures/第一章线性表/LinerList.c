/* 实现线性表的基本操作 */
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#define InitSize 10

typedef int Elemtype;

typedef struct LinearList {
    Elemtype *data;
    int MaxSize;
    int length;
} SeqList;

void InitList(SeqList *L) {
    /*动态分配内存空间*/
    L->data = (Elemtype *)malloc(sizeof(Elemtype) * InitSize);
    /*
        sizeof函数表示一个元素占多少字节，这里也就是申请InitSize个Elemtype元素的空间
        maalloc函数返回申请到的内存起始地址。
        L->data指针，指向刚申请的连续数组空间。
    */
    L->length = 0;
    /*
        这里表示的是当前顺序表中的有效元素个数为0，也就是顺序表的长度为0。
        目前只是进行初始化顺序表，并未向其中添加数据，只是开辟了一块内存空间而已，其顺序表内部，仍然是空的。
    */
    L->MaxSize = InitSize;
    /*
        这里设置了顺序表的最大容量，由于我们刚刚创建，因此最大容量就是初始化的容量
    */
}

void ExpandList(SeqList *L, int expanded_len) {
    /*
    实现思路：
        1. 开辟一个在原来的MaxSize的基础上，扩充expanded_len大小的内存空间
        2. 将原来内存空间内的元素复制到新的区域中
        3. 释放掉原来的顺序表所占用的内存空间
    */
    Elemtype *old_data = L->data; // 指向原来的连续内存空间地址
    L->data = (Elemtype *)malloc(sizeof(Elemtype) * (L->MaxSize + expanded_len));
    for (int i = 0; i < L->length; i++) {
        L->data[i] = old_data[i];
    };
    L->MaxSize = L->MaxSize + expanded_len;
    free(old_data);
}
// 实现插入元素功能
/*
    分析：
    对于插入元素我们首先思考需要几个参数？
    1. 需要知道往哪个顺序表中插入？
    2. 需要知道往哪个位置插入？
    3. 需要知道插入的元素是什么？
*/
int InsertElem(SeqList *L, int p, Elemtype e) {
    if (L == NULL || p < 0 || p > L->length) {
        printf("代码执行错误，请检查插入位置是否合理？");
        return -1;
    };

    if (L->length >= L->MaxSize) {
        printf("顺序表已经满了哦~等我先扩展一下，再重新插进去");
        ExpandList(L, InitSize);
    };
    /* 实现思路：
        1. 需要将第p个位置元素开始，往后的每一个元素的位置都向后移动一个，这样将第p个位置空出来
        2. 在第p个位置放入元素e
        3. 让整个元素表的长度加1
    */

    for (int i = L->length - 1; i >= p; i--) {
        /* 分析一下
            首先定义for循环中的变量i，由于我们要移动的是所有的元素，所以要将i的初始值设置为
            线性表的长度，对于由于是的从第p个位置以后的元素需要被移动，也就是p要小于i的值。
            再让i进行自减，直到i比p小（此时就是第p-1个位置的元素了）。
        */
        L->data[i + 1] = L->data[i]; // 这一步是让第i个元素的值取他的前一个元素的值 
        // for (int j = 0; j < L->length; j++) {
        //     printf("%d ", L->data[j]);
        // }
        // printf("\n");
    }
    L->data[p] = e; // 在位置i处插入元素e 
    L->length++;
    return 0;
    /* 举一个例子理解一下吧：
        假设我们有一个线性表L，长度为5，里面大概长这个样子：[1,2,3,4,5] 现在我们想要从第2个位置插入元素e=1，
        也就是2和3之间（因为计算机中的元素序号是从0开始的哦～），那么我们也就得到了基本参数：L, p=2,e=1
        我们开始咯~：
            初始化 i = 5 , p = 2 , e = 1 ;
            判断 i >= p ? 成立啦！
            那我们就把最后一个元素5，移动到位置5上
            就变成了[1,2,3,4,5,5]，
            然后我们让i-1 = 4
            判断 i >= p ? 成立啦！
            那我们就把倒数第二个元素4，移动到位置4上，
            就变成了[1,2,3,4,4,5]，
            然后我们让i-1 = 3
            依此类推：
            [1,2,3,3,4,5]
            i = 2
            [1,2,2,3,4,5]
            i = 1 < p = 2
            ok，到这里，此时的代码就运行完了，然后让我们的元素9插进来吧：
            就变成[1,2,9,3,4,5]了！
            是不是很精彩呐？
    */
}

Elemtype DeleteElem(SeqList *L, int p) {
    /*
        根据位置删除元素
    */
    if (L == NULL || p < 0 || p > L->length) {
        printf("代码执行错误，检查要删除的元素位置是否准确");
        return -1;
    }

    // 记录第p个位置的元素e的值
    Elemtype e = L->data[p];

    for (int i = p; i < L->length - 1; i++) {
        /* code */
        L->data[i] = L->data[i + 1];
    }
    L->length--;

    return e;
}

int GetLength(SeqList *L) {
    // 获取顺序表的长度
    int elem_num = L->length;

    return elem_num;
}
bool isEmpty(SeqList *L) {
    // 判断顺序表是否为空
    if (L->length == 0) {
        return true;
    }
    else {
        return false;
    }
}

void clearList(SeqList *L) {
    // 清空顺序表
    L->length = 0;
}

int SetItem(SeqList *L, int position, Elemtype number) {
    // 实现修改元素的功能
    if (position < 0 || position > L->length || L == NULL) {
        printf("请检查传入位置是否正确？");
        return -1;
    }
    Elemtype old_item = L->data[position];
    Elemtype new_item = number;
    L->data[position] = number;

    printf("\n已经将%d位置的原数据%d,修改为%d。", position, old_item, new_item);
    return 0;

}
void LocateElem(SeqList *L, Elemtype search_elem) {
    // 查找元素的位置
    printf("\n开始查找元素%d",search_elem);
    int total_numbers = 0;
    for (int i = 0; i <= L->length; i++) {
        if (L->data[i] == search_elem) {
            total_numbers ++;
            printf("\n已经找到%d个%d,它在第%d个位置", total_numbers, search_elem, i-1);
        }
    }
    printf("\n查找完成，总共找到%d 个 %d 元素", total_numbers, search_elem);
}
int main(int argc, char const *argv[]) {
    /* code */
    SeqList L;
    InitList(&L);
    SeqList L2;
    InitList(&L2);
    printf("插入元素之前的顺序表\n");
    for (int j = 0; j < 5; j++) {
        InsertElem(&L, j, j + 1);
    };
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    InsertElem(&L, 2, 9);
    printf("\n在2位置插入元素9之后：\n");
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }

    Elemtype n = DeleteElem(&L, 3);
    printf("\n第3个位置的元素的值是：%d", n);
    printf("\n删除元素后的顺序表为：\n");
    for (int i = 0; i < L.length; i++) {
        printf("%d", L.data[i]);
    }

    printf("\n获取当前的顺序表的长度%d", GetLength(&L));
    bool isEmpty_L_result = isEmpty(&L);
    printf("\n这个线性表的判空结果为:%d", isEmpty_L_result);
    bool isEmpty_L2_result = isEmpty(&L2);
    printf("\n这个线性表的判空结果为:%d", isEmpty_L2_result);


    SetItem(&L, 2, 100);
    printf("\n修改第2个位置后的顺序表为：\n");
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    int k[5]= {88, 2, 9, 2, 6};
    for (int i = 5; i <= 9; i++){
        InsertElem(&L,i, k[i-5]);
    }
    printf("\n");
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }

    LocateElem(&L, 88);

    return 0;
}
