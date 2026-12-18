#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include"SCList.h"



// ==================== 基础生命周期管理 ====================

// 1. 创建新节点（next 初始设为 NULL）
ListNode* CreateListNode(int data)
{
    ListNode*newNode=malloc(sizeof(ListNode));
    newNode->next=NULL;
    newNode->data=data;
    return newNode;
}

// 2. 初始化单向循环链表（创建哨兵位头节点，next 指向自己）
ListNode* InitList(void){
    ListNode*dummy=malloc(sizeof(ListNode));
    dummy->next=dummy;
    return dummy;
}

// 3. 销毁单向循环链表（释放所有节点，包括头节点，传入二级指针置 NULL）
void DestroyList(ListNode** phead){
    if(phead==NULL)return;
    if(*phead==NULL)return;

    ListNode*p=(*phead)->next,*q;
    while(p!=*phead)
    {
        q=p->next;
        free(p);
        p=q;
    }
    free(*phead);
    *phead=NULL;
}

// 4. 打印链表（循环结束条件是 p != phead）
void PrintList(ListNode* phead){
    if(phead==NULL)return;
    ListNode*p=phead->next;
    while(p!=phead)
    {
        printf("%d\n",p->data);
        p=p->next;
    }
}

// 5. 判断链表是否为空（phead->next == phead 即为空）
bool EmptyList(ListNode* phead)
{
    if(phead==NULL)return true;
    return phead->next==phead;
}

// 6. 获取链表有效节点个数
size_t SizeList(ListNode* phead)
{
    if(phead==NULL)return 0;
    size_t cnt=0;
    ListNode*p=phead->next;
    while(p!=phead)
    {
        cnt++;
        p=p->next;
    }
    return cnt;
}

// ==================== 增删改查核心接口 ====================

// 7. 尾插（没有 prev，需要找尾节点，其 next 指向 phead）
void PushBackList(ListNode* phead, int data){
    if(phead==NULL)return;
    ListNode*p=phead->next;
    while(p->next!=phead)
    {
        p=p->next;
    }
    ListNode*newNode=CreateListNode(data);
    p->next=newNode;
    newNode->next=phead;
}

// 8. 头插（直接插在 phead 后面，O(1)）
void PushFrontList(ListNode* phead, int data)
{
    if(phead==NULL)return;
    ListNode*newNode=CreateListNode(data);
    newNode->next=phead->next;
    phead->next=newNode;
}

// 9. 尾删（需要同时找尾节点和它的前驱节点）
void PopBackList(ListNode* phead)
{
    if(phead==NULL||EmptyList(phead))return;
    ListNode*p=phead;
    while(p->next->next!=phead)
    {
        p=p->next;
    }
    ListNode*del=p->next;
    p->next=phead;
    free(del);
}

// 10. 头删（直接删 phead->next，O(1)）
void PopFrontList(ListNode* phead){
    if(phead==NULL||EmptyList(phead))return;
    ListNode*del=phead->next;
    phead->next=del->next;
    free(del);
}

// 11. 查找值为 data 的节点，找到返回节点指针，找不到返回 NULL
ListNode* FindList(ListNode* phead, int data){
     if(phead==NULL)return NULL;
    ListNode*p=phead->next;
    while(p!=phead)
    {
        if(p->data==data)return p;
        p=p->next;
    }
    return NULL;
}

// 12. 在 pos 位置【之后】插入值为 data 的节点（单向链表最擅长的 O(1) 操作）
void InsertAfterList(ListNode* pos, int data)
{
    if(pos==NULL)return;
    ListNode*newNode=CreateListNode(data);
    if(newNode==NULL)
    {
        perror("malloc failed");
        exit(1);
    }
    newNode->next=pos->next;
    pos->next=newNode;
}

// 13. 删除 pos 位置【之后】的节点（注意避开删掉哨兵位头节点）
void EraseAfterList(ListNode* pos)
{
    if(pos==NULL)return;
    ListNode*del=pos->next;
    
    pos->next=del->next;
    free(del);
}