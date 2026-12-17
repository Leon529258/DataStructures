#include "LinkedList.h"
#include <stdio.h>

int main(void)
{
    ListNode head;
    InitList(&head);

    pushback(&head, 10);
    pushback(&head, 20);
    pushfront(&head, 5);
    InsertNode(&head, 3, 15);

    printf("链表：");
    printList(head);

    DeleteNode(&head, 2);
    printf("删除第2个之后：");
    printList(head);

    DestroyList(&head);
    return 0;
}