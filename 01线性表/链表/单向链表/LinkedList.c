#include<stdio.h>
#include"LinkedList.h"
#include<stdlib.h>

ListNode CreateNode(int data)
{
    ListNode(L)=malloc(sizeof(Node));
    if(L==NULL){
        perror("malloc failed");
        exit(1);
    }
    (L)->data=data;
    (L)->next=NULL;
    return (L);
}

void initList(ListNode*L)
{
    (*L)=malloc(sizeof(Node));
    if((*L)==NULL)
    {
        perror("malloc failed");
        exit(1);
    }
    (*L)->next=NULL;
}

void DestroyList(ListNode*L)
{
    if(L==NULL)return;
    if(*L==NULL)return;

    ListNode p=*L;
    ListNode q;
    while(p!=NULL)
    {
        q=p->next;
        free(p);
        p=q;
    }
    *L=NULL;
}

void InsertNode(ListNode*L,int pos,int val)
{
    if(pos<1)
    {
        return;
    }

    if(L==NULL)return;

   

    ListNode newNode=CreateNode(val);
    
    ListNode p=*L;
    for(int i=1;i<pos-1&&p!=NULL;i++)
    {
        p=p->next;
    }
    if(p==NULL)
    {
        free(newNode);
        return;
    }
    newNode->next=p->next;
    p->next=newNode;
}

void DeleteNode(ListNode*L,int pos)
{
    if(L==NULL)return;
    if(*L==NULL)return;
    if(pos<1)return;

    ListNode p=*L;
    for(int i=1;i<pos-1&&p!=NULL;i++)
    {
        p=p->next;
    }
    if(p==NULL||p->next==NULL)return;
    ListNode del=p->next;
    p->next=del->next;
    free(del);
}

void pushback(ListNode*L,int data)
{
    if(L==NULL)return;
    ListNode p=*L;
    while(p->next!=NULL)
    {
        p=p->next;
    }
    ListNode newNode=CreateNode(data);
    p->next=newNode;
}

void pushfront(ListNode*L,int data)
{
    if(L==NULL)return;
    ListNode newNode=CreateNode(data);
    ListNode temp=(*L)->next;
    (*L)->next=newNode;
    newNode->next=temp;

}

void printList(ListNode L)
{
    if(L==NULL)return;
    ListNode p=L->next;
    while(p!=NULL)
    {
        printf("%d\n",p->data);
        p=p->next;
    }
    printf("\n");
}