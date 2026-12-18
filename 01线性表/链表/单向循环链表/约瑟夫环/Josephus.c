#include<stdio.h>
#include<stdlib.h>

typedef struct ListNode{
    int data;
    struct ListNode*next;
}ListNode;

// 1. 创建新节点
ListNode* CreateListNode(int data) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    if (newNode == NULL) {
        perror("malloc failed");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}
// 2. 创建包含 n 个节点的无头单向循环链表，返回尾节点（方便找第 1 个节点的前驱）
ListNode*CreatCircle(int n)
{
    if(n<=0)return NULL;
    ListNode*head=CreatCircle(1);
    ListNode*tail=head;
    for(int i=2;i<=n;i++)
    {
        tail->next=CreatCircle(i);
        tail=tail->next;
    }
    tail->next=head;
    return tail;
}

void Solve(int n,int m)
{
    if(n<=0||m<=0)return;

    ListNode*pre=CreateCircle(n),*cur=pre->next;
    printf("出列顺序：");
    while(cur->next!=cur)
    {
        // 报数 m 次，cur 本身算第 1 下，所以只需往后走 m - 1 步
        for (int i = 1; i < m; i++) {
            pre = cur;
            cur = cur->next;
        }
        // cur 报到 m，出列
        printf("%d ", cur->data);
        pre->next = cur->next;
        free(cur);
        // 下一个人从 1 重新开始报数
        cur = pre->next;
    }
    printf("\n最后幸存者: %d\n", cur->data);
    free(cur);
}

int main(void) {
    int n = 5, m = 3;
    printf("测试: n = %d, m = %d\n", n, m);
    SolveJosephus(n, m);  // 预期出列: 3 1 5 2，幸存者: 4
    return 0;
}