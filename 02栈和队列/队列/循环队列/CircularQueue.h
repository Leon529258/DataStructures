#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXSIZE 6   // 故意设小一点，方便等会儿测试“绕圈”和“队满”
                    // （牺牲一个空间法，实际最多能存 MAXSIZE - 1 = 5 个元素）

typedef struct CircularQueue {
    int a[MAXSIZE];
    int front;      // 队头下标：指向当前队头元素
    int rear;       // 队尾下标：指向下一个入队元素要放的位置
} CircularQueue;

// ==================== 基础状态管理 ====================

// 1. 初始化队列（front = 0, rear = 0）
void InitQueue(CircularQueue* pq);

// 2. 判断队列是否为空（front == rear）
bool EmptyQueue(CircularQueue* pq);

// 3. 判断队列是否已满（(rear + 1) % MAXSIZE == front）
bool FullQueue(CircularQueue* pq);

// 4. 获取队列元素个数（(rear - front + MAXSIZE) % MAXSIZE）
int SizeQueue(CircularQueue* pq);

// ==================== 核心操作接口 ====================

// 5. 入队（先判满，再放入 a[rear]，然后 rear = (rear + 1) % MAXSIZE）
void PushQueue(CircularQueue* pq, int data);

// 6. 出队（先判空，然后 front = (front + 1) % MAXSIZE）
void PopQueue(CircularQueue* pq);

// 7. 获取队头元素（返回 a[front]）
int FrontQueue(CircularQueue* pq);

// 8. 获取队尾元素（注意 rear 指向下一位，所以队尾是 (rear - 1 + MAXSIZE) % MAXSIZE）
int BackQueue(CircularQueue* pq);

#endif // CIRCULARQUEUE_H