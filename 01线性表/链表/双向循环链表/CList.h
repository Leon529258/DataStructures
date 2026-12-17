#ifndef CLIST_H
#define CLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 双向循环链表节点结构
typedef struct ListNode {
    int data;                 // 数据域
    struct ListNode* prev;    // 指向前驱节点
    struct ListNode* next;    // 指向后继节点
} ListNode;

// ==================== 基础生命周期管理 ====================

// 1. 创建新节点（prev 和 next 初始可设为 NULL）
ListNode* CreateListNode(int data);

// 2. 初始化循环链表（创建哨兵位头节点，prev 和 next 都指向自己）
ListNode* InitList(void);

// 3. 销毁循环链表（释放所有节点，包括头节点，传入二级指针置 NULL）
void DestroyList(ListNode** phead);

// 4. 打印链表（注意循环结束条件是 p != phead）
void PrintList(ListNode* phead);

// 5. 判断链表是否为空（phead->next == phead 即为空）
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

// 13. 删除 pos 位置的节点（注意不要删掉头节点）
void EraseList(ListNode* pos);

#endif // CLIST_H