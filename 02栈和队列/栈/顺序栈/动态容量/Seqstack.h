#ifndef DYNSTACK_H
#define DYNSTACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Stack {
    int* a;         // 指向堆区动态数组的指针
    int top;        // 栈顶下标（初始化为 -1，表示空栈）
    int capacity;   // 当前分配的最大容量
} Stack;

// 1. 初始化栈
void InitStack(Stack* ps);

// 2. 销毁栈（释放动态内存，防止内存泄漏）
void DestroyStack(Stack* ps);

// 3. 判断栈是否为空
bool EmptyStack(Stack* ps);

// 4. 获取元素个数
int SizeStack(Stack* ps);

// 5. 入栈（满了自动 2 倍扩容）
void PushStack(Stack* ps, int data);

// 6. 出栈
void PopStack(Stack* ps);

// 7. 获取栈顶元素
int TopStack(Stack* ps);

#endif // DYNSTACK_H