#ifndef LINKEDSTACK_H
#define LINKEDSTACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 栈节点（就是单向链表节点）
typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

// 链式栈结构（用哨兵位头节点 + size 方便 O(1) 求长度）
typedef struct LinkedStack {
    ListNode* head;   // 哨兵位头节点（head->next 永远指向栈顶元素）
    int size;         // 当前元素个数
} LinkedStack;

// ==================== 基础生命周期管理 ====================

// 1. 初始化链式栈（创建哨兵位头节点，head->next = NULL，size = 0）
void InitStack(LinkedStack* ps);

// 2. 销毁链式栈（释放所有数据节点 + 哨兵位头节点，重置状态）
void DestroyStack(LinkedStack* ps);

// 3. 判断栈是否为空（head->next == NULL）
bool EmptyStack(LinkedStack* ps);

// 4. 获取栈中有效元素个数（直接返回 size）
int SizeStack(LinkedStack* ps);

// ==================== 核心操作接口 ====================

// 5. 入栈（头插：插在哨兵位 head 后面）
void PushStack(LinkedStack* ps, int data);

// 6. 出栈（头删：删除 head->next，记得 free）
void PopStack(LinkedStack* ps);

// 7. 获取栈顶元素（返回 head->next->data）
int TopStack(LinkedStack* ps);

#endif // LINKEDSTACK_H