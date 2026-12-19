#include"SeqStack.h"
#include <stdio.h>
#include <stdbool.h>




//typedef struct Stack {
  //  int a[MAXSIZE];   // 静态数组
    //int top;          // 栈顶下标（初始化为 -1，表示空栈）
//} Stack;


// ==================== 基础状态管理 ====================

// 1. 初始化栈（将 top 置为 -1）
void InitStack(Stack* ps)
{
    if(ps==NULL)return;
     ps->top=-1;
}

// 2. 判断栈是否为空（top == -1）
bool EmptyStack(Stack* ps){
    if(ps==NULL)return true;
    return ps->top==-1;
}

// 3. 判断栈是否已满（top == MAXSIZE - 1）
bool FullStack(Stack* ps){
    if(ps==NULL)return false;
    return ps->top==MAXSIZE-1;
}

// 4. 获取栈中有效元素个数（top + 1）
int SizeStack(Stack* ps){
    if(ps==NULL)return 0;
    return ps->top+1;
}

// ==================== 核心操作接口 ====================

// 5. 入栈（先判满，再 top++ 赋值）
void PushStack(Stack* ps, int data){
    if(ps==NULL)return;
    if(FullStack(ps))return;
    ps->a[++(ps->top)]=data;
}

// 6. 出栈（先判空，再 top--）
void PopStack(Stack* ps)
{
    if(EmptyStack(ps))return;
     (ps->top)--;
}

// 7. 获取栈顶元素（注意判空）
int TopStack(Stack* ps)
{
    if(ps==NULL||EmptyStack(ps))return 0;
    
     return ps->a[ps->top];
}

