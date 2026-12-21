#include <stdio.h>
#include "LinkedQueue.h"

int main(void) {
    LinkedQueue q;
    InitQueue(&q);

    // 1. 初始化测试
    printf("初始化后是否为空: %s, 元素个数: %d\n",
           EmptyQueue(&q) ? "是" : "否", SizeQueue(&q));

    // 2. 入队测试：10, 20, 30, 40
    PushQueue(&q, 10);
    PushQueue(&q, 20);
    PushQueue(&q, 30);
    PushQueue(&q, 40);
    printf("--- 入队 10, 20, 30, 40 后 ---\n");
    printf("元素个数: %d, 队头: %d, 队尾: %d\n",
           SizeQueue(&q), FrontQueue(&q), BackQueue(&q));

    // 3. 逐个出队直到删空（预期：10 20 30 40）
    printf("--- 全部出队 ---\n");
    while (!EmptyQueue(&q)) {
        printf("%d ", FrontQueue(&q));
        PopQueue(&q);
    }
    printf("\n删空后是否为空: %s, 元素个数: %d\n",
           EmptyQueue(&q) ? "是" : "否", SizeQueue(&q));
    PopQueue(&q); // 空队列再出队，验证不会崩溃

    // 4. 关键测试：删空后再入队，验证 rear 是否正确归位
    PushQueue(&q, 99);
    PushQueue(&q, 100);
    printf("--- 删空后再入队 99, 100 ---\n");
    printf("元素个数: %d, 队头: %d, 队尾: %d\n",
           SizeQueue(&q), FrontQueue(&q), BackQueue(&q));

    // 5. 销毁队列
    DestroyQueue(&q);
    printf("--- 销毁后 front 是否为 NULL: %s, size: %d ---\n",
           q.front == NULL ? "是(正常)" : "否", q.size);

    return 0;
}