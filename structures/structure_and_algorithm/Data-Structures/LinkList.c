#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *InitList() {
    Node *head = malloc(sizeof(Node)); // 分配一个动态内存空间，用来放头结点，大小为一个结点的大小。
    if (head == NULL) {
        exit(1);
    } // 如果头结点为NULL，那就说明申请内存空间失败
    head->next = NULL; // 头结点指向的下一个结点的地址为空，就说明没有下一个结点。
    return head; // 返回头结点，结合函数返回的类型，就是传输了头结点的地址。
}

bool isEmpty(Node *head) {
    return head->next == NULL;
}

void insertNode(Node *postion, Node *insert_node) {
    Node *local_node = postion->next; // 这是需要插入位置的结点原本指向的结点位置是local_node
    insert_node->next = local_node;
    postion->next = insert_node;
}


void value_insertNode(Node *positon, int value) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        exit(EXIT_FAILURE);
    }

    new_node->data = value;
    insertNode(positon, new_node);
}

bool insert_node_anywhere(Node *head, int position, int value) {
    /*
        插入过程中，链表实际上有三种插入方式，头部插入、尾部插入以及在任意地方插入，
        这里我考虑是将三种方式合并在一个位置里，通过if判断语句进行区分，而不是写成三种函数。
        事实上实现思路和方式一致。
        整体思路如下：
        1. 如果传入的position为0，那么就是头插法。
        2. 如果传入的position正好等于最后一个元素了，那就是尾插法。
        3. 如果传入的positon等于其他任意的值，那就是任意插入位置。
    */
    if (position < 0) {
        exit(EXIT_FAILURE);
    }
    Node *p = head; // 当前结点，因为刚开始，所以是从头结点开始顺着往下找。
    int i = 0;
    while (p != NULL && i < position - 1) {
        p = p->next;
        i++;
    }
    if (p == NULL) {
        exit(EXIT_FAILURE);
    }
    value_insertNode(p, value);
    return true;
}
void printList(const Node *head) {
    const Node *p = head->next;
    if (p == NULL)
    {
        printf("现在是一个空的链表。");
    }
    // printf("%d", p->data);
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }


    
    printf("\n");
}

void insert_head_node(Node *head, int value) {
    // 这里是单独实现头插法的方式
    value_insertNode(head, value);
}

void insert_tail_node(Node *head, int value) {
    // 单独实现尾插法
    Node *tail = head;
    while (tail -> next !=NULL) 
    {
        tail = tail ->next;
    }
    value_insertNode(tail, value);
}

bool delete_node(Node *head, int position) {
    if (position < 0) 
    {
        exit(EXIT_FAILURE);
    }
    Node *p = head;
    int i = 0;
    while (p -> next != NULL && i < position - 1)
    {
        p = p->next;
        i++;
    }
    if (p->next ==NULL || i > position - 1)
    {
        printf("请检查你要删除的位置是否存在？\n");
        return false;
    }
    
    Node *tmp_node = p->next;
    p -> next = tmp_node->next;

    free(tmp_node);

    return true;
}

void clearList(Node *head) {
    Node *tmp = head -> next;
    head -> next =NULL ;
    while (tmp != NULL)
    {
        Node *q = tmp ->next;
        free(tmp);
        tmp = q;
    }
    
}
void findNode(Node *head, int value) {
    /*查找链表中是否有为value这个值的结点*/
    Node *tmp = head;
    int i = 0;
    int total = 0;
    while (tmp != NULL)
    {
        if (tmp -> data == value)
        {
            printf("查找到相同的值为%d的结点，它在第%d个位置\n", value, i);
            total += 1;
        }
        tmp = tmp ->next;
        i++;
    }

    printf("总共找到%d个值为%d的结点\n", total, value);
    
}

int main(int argc, char const *argv[]) {
    Node *list = InitList();
    int initdata[5] = {1,2,3,4,5};
    for (int i = 0; i < 5; i++) {
        insert_node_anywhere(list, i + 1, initdata[i]);
    }

    printList(list);
    insert_node_anywhere(list,3,8);
    printList(list);
    insert_node_anywhere(list,6,9);
    printList(list);
    insert_node_anywhere(list,7,100);
    printList(list);
    insert_node_anywhere(list,0,63);
    printList(list);
    insert_node_anywhere(list,1,76);
    printList(list);

    value_insertNode(list, 88);
    printList(list);

    insert_tail_node(list, 520);
    printList(list);

    delete_node(list, 5);
    printList(list);

    delete_node(list, 12);
    printList(list);
    // clearList(list);
    // printList(list);

    findNode(list,88);
    return 0;
}
