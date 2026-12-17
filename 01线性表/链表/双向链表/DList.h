#ifndef DLIST_H
#define DLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 双向链表节点结构
typedef struct ListNode {
    int data;                 // 数据域
    struct ListNode* prev;    // 指向前驱节点
    struct ListNode* next;    // 指向后继节点
} ListNode;

// ==================== 基础生命周期管理 ====================

// 1. 创建新节点
ListNode* CreateListNode(int data);

// 2. 初始化双向链表（创建哨兵位头节点）
ListNode* InitList(void);

// 3. 销毁双向链表（释放所有节点，包括头节点，传入二级指针方便置 NULL）
void DestroyList(ListNode** phead);

// 4. 打印链表（用于调试）
void PrintList(ListNode* phead);

// 5. 判断链表是否为空（只剩头节点即为空）
bool EmptyList(ListNode* phead);

// 6. 获取链表有效节点个数
size_t SizeList(ListNode* phead);

// ==================== 增删改查核心接口 ====================

// 7. 尾插
void PushBackList(ListNode* phead, int data);

// 8. 头插
void PushFrontList(ListNode* phead, int data);

// 9. 尾删
void PopBackList(ListNode* phead);

// 10. 头删
void PopFrontList(ListNode* phead);

// 11. 查找值为 data 的节点，找到返回节点指针，找不到返回 NULL
ListNode* FindList(ListNode* phead, int data);

// 12. 在 pos 位置之前插入值为 data 的节点
void InsertList(ListNode* pos, int data);

// 13. 删除 pos 位置的节点
void EraseList(ListNode* pos);

#endif // DLIST_H