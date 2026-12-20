#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#define MAX_SIZE 100

typedef struct SequenceStack
{
    int data[MAX_SIZE]; // 通过数组实现顺序栈
    int top; // 栈顶指针
}SeqStack;

void InitStack(SeqStack *stack) {
    stack -> top = -1; // 初始化栈顶指针指向-1.
}

bool push(SeqStack *stack, int elem) {
    if (stack -> top == MAX_SIZE - 1) {
        printf("顺序栈已满");
        exit(EXIT_FAILURE);
    }
    stack -> top += 1; 
    stack -> data[stack->top] = elem;

    return true;
}

bool pop(SeqStack *stack, int *x) {
    if (stack -> top == -1) {
        printf("现在是空栈，无法出栈");
        exit(EXIT_FAILURE);
    }

    *x = stack -> data[stack->top]; // 取出元素
    stack->top -= 1; 

    return true;
}

bool peek(SeqStack *stack, int * x) {
    if (stack -> top == -1) {
        printf("现在是空栈，没有元素");
        exit(EXIT_FAILURE);
    }

    *x = stack -> data[stack -> top];

    return true;
}

bool isEmpty(SeqStack *stack) {
    return stack->top == -1;
}

bool isFull(SeqStack *stack) {
    return stack->top == MAX_SIZE - 1;
}



int main(int argc, char const *argv[])
{
    /* code */
    return 0;
}
