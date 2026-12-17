#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include"CList.h"

// ==================== 基础生命周期管理 ====================

// 1. 创建新节点（prev 和 next 初始可设为 NULL）
ListNode* CreateListNode(int data){
    ListNode*p=malloc(sizeof(ListNode));
    if(p==NULL)return NULL;
    p->data=data;
    p->next=NULL;
    p->prev=NULL;
    return p;
}

// 2. 初始化循环链表（创建哨兵位头节点，prev 和 next 都指向自己）
ListNode* InitList(void){
    ListNode *dummy=(ListNode*)malloc(sizeof(ListNode));
    if(dummy==NULL)return NULL;
    dummy->next=dummy;
     dummy->prev=dummy;
     return dummy;
}

// 3. 销毁循环链表（释放所有节点，包括头节点，传入二级指针置 NULL）
void DestroyList(ListNode** phead){
    if(phead==NULL)return;
    if(*phead==NULL){
        return;
    }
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

// 4. 打印链表（注意循环结束条件是 p != phead）
void PrintList(ListNode* phead)
{
    if(phead==NULL)return;
    ListNode*p=phead->next;
    while(p!=phead)
    {
        printf("%d\n",p->data);
        p=p->next;
    }
    
}

// 5. 判断链表是否为空（phead->next == phead 即为空）
bool EmptyList(ListNode* phead){
    if(phead==NULL)return true;
    return phead->next==phead;
}

// 6. 获取链表有效节点个数
size_t SizeList(ListNode* phead){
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

// 7. 尾插
void PushBackList(ListNode* phead, int data)
{
    if(phead==NULL)return;
    ListNode*newNode=CreateListNode(data);
    if (newNode == NULL) return;
    phead->prev->next=newNode;
    newNode->prev=phead->prev;
    phead->prev=newNode;
    newNode->next=phead;
}

// 8. 头插
void PushFrontList(ListNode* phead, int data){
    if(phead==NULL)return;
    ListNode*newNode=CreateListNode(data);
    if (newNode == NULL) return;
    phead->next->prev=newNode;
    newNode->next=phead->next;
    phead->next=newNode;
    newNode->prev=phead;
}

// 9. 尾删
void PopBackList(ListNode* phead)
{
    if(phead==NULL||phead->next==phead)return;
    ListNode*del=phead->prev;
    del->prev->next=phead;
    phead->prev=del->prev;
    free(del);
}

// 10. 头删
void PopFrontList(ListNode* phead){
    if(phead==NULL||phead->next==phead)return;
    ListNode*del=phead->next;
    del->next->prev=phead;
    phead->next=del->next;
    free(del);
}

// 11. 查找值为 data 的节点，找到返回节点指针，找不到返回 NULL
ListNode* FindList(ListNode* phead, int data)
{
    if(phead==NULL||phead->next==phead)return NULL;
    ListNode*p=phead->next;
    while(p!=phead)
    {
        if(p->data==data)
        return p;
        p=p->next;
    }
    return NULL;
}

// 12. 在 pos 位置之前插入值为 data 的节点
void InsertList(ListNode* pos, int data){
    if(pos==NULL)return;
    ListNode*newNode=CreateListNode(data);
    if(newNode==NULL)return;
    pos->prev->next=newNode;
    newNode->next=pos;
    newNode->prev=pos->prev;
    pos->prev=newNode;
}

// 13. 删除 pos 位置的节点（注意不要删掉头节点）
void EraseList(ListNode* pos){
    if(pos==NULL)return;
    ListNode*p=pos->prev;
    p->next=pos->next;
    pos->next->prev=p;
    free(pos);
}



