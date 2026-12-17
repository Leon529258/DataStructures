#ifndef LINKEDLIST_H
#define LINKEDLIST_H
typedef struct Node{
    int data;
    struct Node*next;
}Node;


typedef Node* ListNode;

void initList(ListNode *L);
void DestroyList(ListNode*L);
ListNode CreateNode(int data);



void InsertNode(ListNode*L,int pos,int val);
void DeleteNode(ListNode*L,int pos);
void pushfront(ListNode*L,int val);
void pushback(ListNode*L,int val);


void PrintList(ListNode L);


#endif