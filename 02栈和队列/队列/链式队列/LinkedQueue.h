#ifndef LINKEDQUEUE_H
#define LINKEDQUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 队列节点（还是单向链表节点）
typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

// 链式队列结构（带哨兵位头节点 + 尾指针 rear + size）
typedef struct LinkedQueue {
    ListNode* front;  // 哨兵位头节点（front->next 才是真正的队头元素）
    ListNode* rear;   // 尾指针（指向最后一个节点；空队列时 rear == front）
    int size;         // 当前元素个数
} LinkedQueue;

// ==================== 基础生命周期管理 ====================

// 1. 初始化链式队列（创建哨兵位，front = rear = 哨兵位，size = 0）
void InitQueue(LinkedQueue* pq);

// 2. 销毁链式队列（释放所有数据节点 + 哨兵位，重置指针和 size）
void DestroyQueue(LinkedQueue* pq);

// 3. 判断队列是否为空（front == rear 或 front->next == NULL）
bool EmptyQueue(LinkedQueue* pq);

// 4. 获取元素个数（直接返回 size）
int SizeQueue(LinkedQueue* pq);

// ==================== 核心操作接口 ====================

// 5. 入队（尾插：新节点挂到 rear->next，然后 rear 往后移）
void PushQueue(LinkedQueue* pq, int data);

// 6. 出队（头删：删除 front->next，注意删完变空时要重置 rear = front）
void PopQueue(LinkedQueue* pq);

// 7. 获取队头元素（返回 front->next->data）
int FrontQueue(LinkedQueue* pq);

// 8. 获取队尾元素（返回 rear->data）
int BackQueue(LinkedQueue* pq);

#endif // LINKEDQUEUE_H