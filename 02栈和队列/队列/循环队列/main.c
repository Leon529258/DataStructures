#include <stdio.h>
#include "CircularQueue.h"

int main(void) {
    CircularQueue q;
    InitQueue(&q);

    // 1. 初始化测试
    printf("初始化后是否为空: %s, 元素个数: %d\n",
           EmptyQueue(&q) ? "是" : "否", SizeQueue(&q));

    // 2. 填满队列测试（MAXSIZE=6，实际最多存 5 个）
    printf("--- 尝试入队 10, 20, 30, 40, 50, 60 ---\n");
    for (int i = 1; i <= 6; i++) {
        PushQueue(&q, i * 10);
    }
    printf("是否已满: %s, 实际个数: %d, 队头: %d, 队尾: %d\n",
           FullQueue(&q) ? "是" : "否", SizeQueue(&q), FrontQueue(&q), BackQueue(&q));

    // 3. 出队 2 个，腾出前面的空间
    printf("--- 出队 2 个元素 ---\n");
    printf("出队: %d\n", FrontQueue(&q)); PopQueue(&q);
    printf("出队: %d\n", FrontQueue(&q)); PopQueue(&q);
    printf("当前个数: %d, 队头: %d, 队尾: %d\n",
           SizeQueue(&q), FrontQueue(&q), BackQueue(&q));

    // 4. 再入队 2 个，验证下标绕圈 (60, 70)
    printf("--- 再入队 60, 70（触发绕圈） ---\n");
    PushQueue(&q, 60);
    PushQueue(&q, 70);
    printf("是否已满: %s, 当前个数: %d, 队头: %d, 队尾: %d\n",
           FullQueue(&q) ? "是" : "否", SizeQueue(&q), FrontQueue(&q), BackQueue(&q));

    // 5. 全部出队（预期: 30 40 50 60 70）
    printf("--- 全部出队 ---\n");
    while (!EmptyQueue(&q)) {
        printf("%d ", FrontQueue(&q));
        PopQueue(&q);
    }
    printf("\n全部出队后是否为空: %s\n", EmptyQueue(&q) ? "是" : "否");

    return 0;
}