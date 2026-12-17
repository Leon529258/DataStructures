#include<stdio.h>
#include<stdlib.h>
#include"DList.h"

ListNode*CreateListNode(int data)
{
    ListNode*newNode=malloc(sizeof(ListNode));
    if(newNode==NULL){
        perror("malloc failed");
        exit(1);
    }
    newNode->data=data;
    newNode->prev=NULL;
    newNode->next=NULL;
    return newNode;
}

ListNode*InitList(void)
{
    ListNode *dummy=(ListNode*)malloc(sizeof(ListNode));
    if(dummy==NULL)return NULL;
    dummy->next=NULL;
    dummy->prev=NULL;
    return dummy;
}

void DestroyList(ListNode** phead)
{
    if(phead==NULL||*phead==NULL)return;

    ListNode*p=*phead;
    ListNode*q;
    while(p!=NULL){
        q=p->next;
        free(p);
        p=q;
    }
    *phead=NULL;
}

void PrintList(ListNode* phead){
    if(phead==NULL)return;
    ListNode*p=phead->next;
    while(p!=NULL)
    {
        printf("%d\n",p->data);
        p=p->next;
    }
    printf("\n");
}

bool EmptyList(ListNode* phead){
    if(phead==NULL)return true;
        return phead->next==NULL;
}

size_t SizeList(ListNode* phead){
    if (phead == NULL)
        return 0;
    size_t cnt = 0;
    ListNode* p = phead->next;
    while (p != NULL)
    {
        cnt++;
        p = p->next;
    }
    return cnt;
}


void PushBackList(ListNode* phead, int data){
    if (phead == NULL)
        return;
    ListNode*newNode=CreateListNode(data);
    ListNode*p=phead;
    while(p->next!=NULL)
    {
        p=p->next;
    }
    p->next=newNode;
    newNode->prev=p;
}

void PushFrontList(ListNode* phead, int data){
    if(phead==NULL)return;

    ListNode*newNode=CreateListNode(data);
    ListNode*p=phead->next;
    phead->next=newNode;
    newNode->next=p;
    newNode->prev=phead;
    if(p!=NULL)
    {
        p->prev=newNode;
    }   
}

void PopBackList(ListNode* phead)
{
    if(phead==NULL)return;
    if(phead->next==NULL)return;
    ListNode*p=phead;
    while(p->next!=NULL)
    {
        p=p->next;
    }
    p->prev->next=NULL;
    free(p);
}

void PopFrontList(ListNode* phead){
    if(phead==NULL)return;
    if(phead->next==NULL)return;
    ListNode*del=phead->next;
    phead->next=del->next;
    if(del->next!=NULL)
    {
        del->next->prev=phead;
    }
    free(del);
}

ListNode* FindList(ListNode* phead, int data){
    if(phead==NULL)return NULL;
    if(phead->next==NULL)return NULL;
    ListNode*p=phead->next;
    while(p!=NULL)
    {
        if(p->data==data)
        {
            return p;
        }
        p=p->next;
    }
    return NULL;
}

void InsertList(ListNode* pos, int data){
    if(pos==NULL)return;
ListNode*newNode=CreateListNode(data);
newNode->next=pos;
pos->prev->next=newNode;
newNode->prev=pos->prev;
pos->prev=newNode;
}


void EraseList(ListNode* pos)
{
if(pos==NULL)return;
pos->prev->next=pos->next;
if(pos->next!=NULL)
{
    pos->next->prev=pos->prev;
}
free(pos);
}