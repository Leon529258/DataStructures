#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include"CircularQueue.h"

//#define MAXSIZE 6   // 故意设小一点，方便等会儿测试“绕圈”和“队满”
                    // （牺牲一个空间法，实际最多能存 MAXSIZE - 1 = 5 个元素）

//typedef struct CircularQueue {
  //  int a[MAXSIZE];
    //int front;      // 队头下标：指向当前队头元素
    //int rear;       // 队尾下标：指向下一个入队元素要放的位置
//} CircularQueue;

// ==================== 基础状态管理 ====================

// 1. 初始化队列（front = 0, rear = 0）
void InitQueue(CircularQueue* pq)
{
    if(pq==NULL)return;
    pq->front=0;
    pq->rear=0;
}

// 2. 判断队列是否为空（front == rear）
bool EmptyQueue(CircularQueue* pq)
{
    if(pq==NULL)return true;
    return pq->front==pq->rear;
}

// 3. 判断队列是否已满（(rear + 1) % MAXSIZE == front）
bool FullQueue(CircularQueue* pq)
{
    if(pq==NULL)return false;
    return (pq->rear+1)%MAXSIZE==pq->front;
}

// 4. 获取队列元素个数（(rear - front + MAXSIZE) % MAXSIZE）
int SizeQueue(CircularQueue* pq)
{
    if(pq==NULL)return 0;
    return (pq->rear-pq->front+MAXSIZE)%MAXSIZE;
}

// ==================== 核心操作接口 ====================

// 5. 入队（先判满，再放入 a[rear]，然后 rear = (rear + 1) % MAXSIZE）
void PushQueue(CircularQueue* pq, int data){
    if(pq==NULL||FullQueue(pq))return;
    pq->a[pq->rear]=data;
    pq->rear=(pq->rear+1)%MAXSIZE;
}

// 6. 出队（先判空，然后 front = (front + 1) % MAXSIZE）
void PopQueue(CircularQueue* pq)
{
    if(EmptyQueue(pq))return;
    pq->front=(pq->front+1)%MAXSIZE;
}

// 7. 获取队头元素（返回 a[front]）
int FrontQueue(CircularQueue* pq)
{
    if(pq==NULL||EmptyQueue(pq))return 0;
    return pq->a[pq->front];
}

// 8. 获取队尾元素（注意 rear 指向下一位，所以队尾是 (rear - 1 + MAXSIZE) % MAXSIZE）
int BackQueue(CircularQueue* pq)
{
    if(pq==NULL||EmptyQueue(pq))return 0;
    return pq->a[(pq->rear-1+MAXSIZE)%MAXSIZE]; 
}

