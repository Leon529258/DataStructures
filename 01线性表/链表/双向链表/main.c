#include <stdio.h>
#include "DList.h"

int main(void) {
    // 1. 初始化与判空测试
    ListNode* head = InitList();
    printf("初始化后是否为空: %s, 元素个数: %zu\n",
           EmptyList(head) ? "是" : "否", SizeList(head));

    // 2. 尾插测试：10, 20, 30
    PushBackList(head, 10);
    PushBackList(head, 20);
    PushBackList(head, 30);
    printf("--- 尾插 10, 20, 30 ---\n");
    PrintList(head);

    // 3. 头插测试：5
    PushFrontList(head, 5);
    printf("--- 头插 5 (预期: 5, 10, 20, 30) ---\n");
    PrintList(head);
    printf("当前元素个数: %zu\n", SizeList(head));

    // 4. 查找 + InsertList 测试：在 20 前面插入 15
    ListNode* pos = FindList(head, 20);
    if (pos != NULL) {
        InsertList(pos, 15);
    }
    printf("--- 在 20 前插入 15 (预期: 5, 10, 15, 20, 30) ---\n");
    PrintList(head);

    // 5. 查找 + EraseList 测试：删除 15
    pos = FindList(head, 15);
    if (pos != NULL) {
        EraseList(pos);
    }
    printf("--- 删除 15 (预期: 5, 10, 20, 30) ---\n");
    PrintList(head);

    // 6. 查找不存在的值
    printf("查找 999 的结果: %s\n",
           FindList(head, 999) == NULL ? "未找到(正常)" : "错误");

    // 7. 头删与尾删测试
    PopFrontList(head); // 删掉 5
    PopBackList(head);  // 删掉 30
    printf("--- 头删和尾删后 (预期: 10, 20) ---\n");
    PrintList(head);

    // 8. 边界测试：把剩下的节点全部删空，再多删一次看是否崩溃
    PopBackList(head);
    PopFrontList(head);
    PopBackList(head);  // 空表再删，验证安全性
    printf("--- 全部删空后是否为空: %s, 元素个数: %zu ---\n",
           EmptyList(head) ? "是" : "否", SizeList(head));

    // 9. 销毁链表（记得先改好 DList.c 里 DestroyList 的判断条件！）
    DestroyList(&head);
    printf("--- 销毁后 head 是否为 NULL: %s ---\n",
           head == NULL ? "是(正常)" : "否(未置空)");

    return 0;
}