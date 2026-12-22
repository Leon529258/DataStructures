#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
#define max_size 100

typedef char BTDataType;

typedef struct TreeNode {
    BTDataType data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

//补充队列结构体定义
typedef struct{
    TreeNode *nodes[max_size];
    int front;
    int rear;
}Queue;

void visit(TreeNode* node);
void initQueue(Queue* q);
void enQueue(Queue* q, TreeNode* root);
bool EmptyQueue(Queue* q);
TreeNode* deQueue(Queue* q);

// 1. 创建单个节点
TreeNode* CreateNode(BTDataType val)
{
    TreeNode*node=malloc(sizeof(TreeNode));
    if(node==NULL)
    {
        perror("malloc failed");
        exit(1);
    }
    node->data=val;
    node->left=NULL;
    node->right=NULL;
    return node;
}

// 2. 销毁整棵树（注意用后序）
void DestroyTree(TreeNode* root)
{
if (root == NULL) return;
    DestroyTree(root->left);
    DestroyTree(root->right);
    free(root);
}

// 3. 三大递归遍历（DFS）
void PreOrder(TreeNode* root)
{
    if(root==NULL)return;
    visit(root);
    PreOrder(root->left);
    PreOrder(root->right);
}   // 前序：根 -> 左 -> 右
void InOrder(TreeNode* root)
{
    if(root==NULL)return;
    InOrder(root->left);
     visit(root);
    InOrder(root->right);
}    // 中序：左 -> 根 -> 右
void PostOrder(TreeNode* root)
{
     if(root==NULL)return;
    PostOrder(root->left);
    PostOrder(root->right);
     visit(root);
} // 后序：左 -> 右 -> 根

// 4. 层序遍历（BFS，用队列实现）
void LevelOrder(TreeNode* root)
{
    if(root==NULL)return;
    Queue q;
    initQueue(&q);
    enQueue(&q,root);
    while(!EmptyQueue(&q))
    {
        TreeNode*cur=deQueue(&q);
        visit(cur);
        if(cur->left)enQueue(&q,cur->left);
        if(cur->right)enQueue(&q,cur->right);
    }
}

// 5. 基础属性计算（练递归）
int TreeSize(TreeNode* root)
{
    if(root==NULL)return 0;
    return 1+TreeSize(root->left)+TreeSize(root->right);
}       // 节点总数
int TreeLeafSize(TreeNode* root)
{
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL)
        return 1;
      return TreeLeafSize(root->left) + TreeLeafSize(root->right);  
}   // 叶子节点数
int TreeHeight(TreeNode* root)
{
    if(root==NULL)return 0;
    int lh=TreeHeight(root->left);
    int rh=TreeHeight(root->right);
    return lh>rh?(lh+1):(rh+1);
}     // 树高/深度


//补充接口
void visit(TreeNode*node)
{
    if (node==NULL)return;
    printf("%c ",node->data);
}

void initQueue(Queue*q)
{
    if(q==NULL)return;
    q->front=0;
    q->rear=0;
}

void enQueue(Queue*q,TreeNode*root)
{
    if(q==NULL||root==NULL)return;
    if ((q->rear + 1) % max_size == q->front)
    return;
    q->nodes[q->rear]=root;
    q->rear=(q->rear+1)%max_size;
}

bool EmptyQueue(Queue*q)
{
    if(q==NULL)return true;
    return q->front==q->rear;
}

TreeNode*deQueue(Queue*q)
{
    if(q==NULL||EmptyQueue(q))return NULL;
    TreeNode*ret=q->nodes[q->front];
    q->front=(q->front+1)%max_size;
    return ret;
}