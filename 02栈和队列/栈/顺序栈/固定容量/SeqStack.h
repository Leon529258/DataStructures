#ifndef SEQSTACK_H
#define SEQSTACK_H

#include <stdio.h>
#include <stdbool.h>

#define MAXSIZE 100   // 固定最大容量

// 固定容量顺序栈结构
typedef struct Stack {
    int a[MAXSIZE];   // 静态数组
    int top;          // 栈顶下标（初始化为 -1，表示空栈）
} Stack;

// ==================== 基础状态管理 ====================

// 1. 初始化栈（将 top 置为 -1）
void InitStack(Stack* ps);

// 2. 判断栈是否为空（top == -1）
bool EmptyStack(Stack* ps);

// 3. 判断栈是否已满（top == MAXSIZE - 1）
bool FullStack(Stack* ps);

// 4. 获取栈中有效元素个数（top + 1）
int SizeStack(Stack* ps);

// ==================== 核心操作接口 ====================

// 5. 入栈（先判满，再 top++ 赋值）
void PushStack(Stack* ps, int data);

// 6. 出栈（先判空，再 top--）
void PopStack(Stack* ps);

// 7. 获取栈顶元素（注意判空）
int TopStack(Stack* ps);

#endif // SEQSTACK_H