#include "LinkedQueue.h"

// 1. 初始化链式队列（创建哨兵位，front = rear = 哨兵位，size = 0）
void InitQueue(LinkedQueue* pq) {
    if (pq == NULL) return;
    ListNode* sentinel = (ListNode*)malloc(sizeof(ListNode));
    if (sentinel == NULL) {
        perror("malloc failed");
        exit(1);
    }
    sentinel->next = NULL;
    pq->front = sentinel;
    pq->rear = sentinel;
    pq->size = 0;
}

// 2. 销毁链式队列（释放所有数据节点 + 哨兵位，重置指针和 size）
void DestroyQueue(LinkedQueue* pq) {
    if (pq == NULL) return;
    ListNode* cur = pq->front;
    while (cur != NULL) {
        ListNode* nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    pq->front = NULL;
    pq->rear = NULL;
    pq->size = 0;
}

// 3. 判断队列是否为空（front == rear 或 front == NULL）
bool EmptyQueue(LinkedQueue* pq) {
    if (pq == NULL || pq->front == NULL) return true;
    return pq->front == pq->rear;
}

// 4. 获取元素个数（直接返回 size）
int SizeQueue(LinkedQueue* pq) {
    if (pq == NULL) return 0;
    return pq->size;
}

// 5. 入队（尾插：新节点挂到 rear->next，然后 rear 往后移）
void PushQueue(LinkedQueue* pq, int data) {
    if (pq == NULL || pq->front == NULL || pq->rear == NULL) return;
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    if (newNode == NULL) {
        perror("malloc failed");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;

    pq->rear->next = newNode;
    pq->rear = newNode;
    pq->size++;
}

// 6. 出队（头删：删除 front->next，注意删完变空时要重置 rear = front）
void PopQueue(LinkedQueue* pq) {
    if (pq == NULL || EmptyQueue(pq)) return;
    ListNode* del = pq->front->next;
    pq->front->next = del->next;

    // 关键：如果删掉的是最后一个元素，必须把 rear 退回哨兵位，防止变野指针
    if (pq->rear == del) {
        pq->rear = pq->front;
    }
    free(del);
    pq->size--;
}

// 7. 获取队头元素（返回 front->next->data）
int FrontQueue(LinkedQueue* pq) {
    if (pq == NULL || EmptyQueue(pq)) return -1;
    return pq->front->next->data;
}

// 8. 获取队尾元素（返回 rear->data）
int BackQueue(LinkedQueue* pq) {
    if (pq == NULL || EmptyQueue(pq)) return -1;
    return pq->rear->data;
}