#ifndef SCLIST_H
#define SCLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 单向循环链表节点结构（只有 next 指针）
typedef struct ListNode {
    int data;                 // 数据域
    struct ListNode* next;    // 指向后继节点
} ListNode;

// ==================== 基础生命周期管理 ====================

// 1. 创建新节点（next 初始设为 NULL）
ListNode* CreateListNode(int data);

// 2. 初始化单向循环链表（创建哨兵位头节点，next 指向自己）
ListNode* InitList(void);

// 3. 销毁单向循环链表（释放所有节点，包括头节点，传入二级指针置 NULL）
void DestroyList(ListNode** phead);

// 4. 打印链表（循环结束条件是 p != phead）
void PrintList(ListNode* phead);

// 5. 判断链表是否为空（phead->next == phead 即为空）
bool EmptyList(ListNode* phead);

// 6. 获取链表有效节点个数
size_t SizeList(ListNode* phead);

// ==================== 增删改查核心接口 ====================

// 7. 尾插（没有 prev，需要找尾节点，其 next 指向 phead）
void PushBackList(ListNode* phead, int data);

// 8. 头插（直接插在 phead 后面，O(1)）
void PushFrontList(ListNode* phead, int data);

// 9. 尾删（需要同时找尾节点和它的前驱节点）
void PopBackList(ListNode* phead);

// 10. 头删（直接删 phead->next，O(1)）
void PopFrontList(ListNode* phead);

// 11. 查找值为 data 的节点，找到返回节点指针，找不到返回 NULL
ListNode* FindList(ListNode* phead, int data);

// 12. 在 pos 位置【之后】插入值为 data 的节点（单向链表最擅长的 O(1) 操作）
void InsertAfterList(ListNode* pos, int data);

// 13. 删除 pos 位置【之后】的节点（注意避开删掉哨兵位头节点）
void EraseAfterList(ListNode* pos);

#endif // SCLIST_H