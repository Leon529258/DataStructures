#include <stdio.h>
#include "Seqstack.h"

int main(void) {
    Stack s;
    InitStack(&s);

    // 1. 初始化与空栈测试
    printf("初始化后是否为空: %s, 元素个数: %d, 初始容量: %d\n",
           EmptyStack(&s) ? "是" : "否", SizeStack(&s), s.capacity);

    // 2. 压入 15 个元素，触发自动扩容 (10 -> 20)
    printf("--- 入栈 1 ~ 15 ---\n");
    for (int i = 1; i <= 15; i++) {
        PushStack(&s, i);
    }
    printf("当前元素个数: %d, 扩容后容量: %d, 栈顶元素: %d\n",
           SizeStack(&s), s.capacity, TopStack(&s));

    // 3. 逐个出栈测试（预期从 15 到 1）
    printf("--- 逐个出栈 ---\n");
    while (!EmptyStack(&s)) {
        printf("%d ", TopStack(&s));
        PopStack(&s);
    }
    printf("\n");

    // 4. 空栈边界测试
    printf("--- 全部出栈后是否为空: %s, 元素个数: %d ---\n",
           EmptyStack(&s) ? "是" : "否", SizeStack(&s));
    PopStack(&s); // 空栈再出栈，验证不会崩溃

    // 5. 销毁栈
    DestroyStack(&s);
    printf("--- 销毁后 a 是否为 NULL: %s, capacity: %d ---\n",
           s.a == NULL ? "是(正常)" : "否", s.capacity);

    return 0;
}