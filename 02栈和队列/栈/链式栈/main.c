#include <stdio.h>
#include "LinkedStack.h"

int main(void) {
    LinkedStack s;
    InitStack(&s);

    // 1. 初始化与空栈测试
    printf("初始化后是否为空: %s, 元素个数: %d\n",
           EmptyStack(&s) ? "是" : "否", SizeStack(&s));

    // 2. 入栈测试：10, 20, 30, 40
    PushStack(&s, 10);
    PushStack(&s, 20);
    PushStack(&s, 30);
    PushStack(&s, 40);
    printf("--- 入栈 10, 20, 30, 40 后 ---\n");
    printf("当前元素个数: %d, 栈顶元素: %d\n", SizeStack(&s), TopStack(&s));

    // 3. 逐个出栈测试（预期: 40 30 20 10）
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
    printf("--- 销毁后 head 是否为 NULL: %s, size: %d ---\n",
           s.head == NULL ? "是(正常)" : "否", s.size);

    return 0;
}