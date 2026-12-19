#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include"Seqstack.h"

//typedef struct Stack {
  //  int* a;         // 指向堆区动态数组的指针
    //int top;        // 栈顶下标（初始化为 -1，表示空栈）
    //int capacity;   // 当前分配的最大容量
//} Stack;

// 1. 初始化栈
void InitStack(Stack* ps){
    if(ps==NULL)return;
    ps->top=-1;
    ps->capacity=10;
    ps->a=malloc(ps->capacity*sizeof(int));
    if(ps->a==NULL){
        perror("malloc failed");
       exit(1);
    }
}

// 2. 销毁栈（释放动态内存，防止内存泄漏）
void DestroyStack(Stack* ps){
    if(ps==NULL)return;
    free(ps->a);
    ps->a=NULL;
    ps->top=-1;
    ps->capacity=0;
}

// 3. 判断栈是否为空
bool EmptyStack(Stack* ps){
    if(ps==NULL)return true;
    return ps->top==-1;
}

// 4. 获取元素个数
int SizeStack(Stack* ps){
    if(ps==NULL)return 0;
    return ps->top+1;
}

// 5. 入栈（满了自动 2 倍扩容）
void PushStack(Stack* ps, int data){
    if(ps==NULL)return;
    if(SizeStack(ps)>=ps->capacity)
    {
        int*newarr=realloc(ps->a,2*ps->capacity*sizeof(int));
        if(newarr==NULL){
            perror("realloc failed");
            exit(1);
        }
        ps->a=newarr;
        ps->capacity*=2;   
    }
    ps->a[++(ps->top)]=data;
}

// 6. 出栈
void PopStack(Stack* ps){
   if(ps==NULL||EmptyStack(ps))return;
    ps->top--;

}

// 7. 获取栈顶元素
int TopStack(Stack* ps)
{
    if(ps==NULL||EmptyStack(ps))return 0;
    return ps->a[ps->top];
}

