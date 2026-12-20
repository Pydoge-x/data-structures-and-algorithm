#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct LinkStack
{
    int data;
    struct LinkStack *next;
}LinkStack;

LinkStack * InitHeadLinkStack() {
    LinkStack *head = malloc(sizeof(LinkStack));
    head->next = NULL;
    return head;
}

LinkStack * InitNoHeadLinkStack() {
    return NULL; // 这种方式在应用的时候，必须要声明一个栈顶指针
}

void push_isHead(LinkStack *stack, int value) {
    LinkStack *new_node = malloc(sizeof(LinkStack));
    new_node->data = value;
    new_node->next = stack->next;
    stack->next = new_node;
}

void push_nonHead(LinkStack * *stack, int value) {
    LinkStack *new_node = malloc(sizeof(LinkStack));
    new_node->data = value;
    new_node->next = *stack;
    *stack = new_node;
}


void pop_isHead(LinkStack *stack) {
    LinkStack *tmp = stack->next;
    stack->next = tmp->next;
    free(tmp);
}

void pop_nonHead(LinkStack * *stack) {
    LinkStack *tmp = *stack;
    *stack = tmp->next;
    free(tmp);
}

void getPeek_nonHead(LinkStack *stack, int *x) {
    *x =  stack-> data;
}

void getPeek_isHead(LinkStack *stack, int *x) {
    *x = stack->next->data;
}

bool isEmpty(LinkStack *stack) {
    return stack ==NULL || stack -> next ==NULL;
}

bool isEmpty_nonhead(LinkStack *top) {
    return top ==NULL;
}

