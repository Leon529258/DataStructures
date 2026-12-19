#include <stdio.h>
#include "SeqStack.h"

int main(void) {
    Stack s;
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

    // 3. 逐个出栈测试（先取栈顶打印，再出栈，预期: 40 30 20 10）
    printf("--- 逐个出栈 ---\n");
    while (!EmptyStack(&s)) {
        printf("%d\n", TopStack(&s));
        PopStack(&s);
    }

    // 4. 空栈边界测试
    printf("--- 全部出栈后 ---\n");
    printf("是否为空: %s, 元素个数: %d\n",
           EmptyStack(&s) ? "是" : "否", SizeStack(&s));
    PopStack(&s); // 空栈再出栈，验证不会崩溃

    // 5. 栈满边界测试
    for (int i = 0; i < MAXSIZE + 5; i++) {
        PushStack(&s, i);
    }
    printf("--- 尝试入栈 %d 个元素后 ---\n", MAXSIZE + 5);
    printf("是否已满: %s, 实际元素个数: %d, 栈顶元素: %d\n",
           FullStack(&s) ? "是" : "否", SizeStack(&s), TopStack(&s));

    return 0;
}