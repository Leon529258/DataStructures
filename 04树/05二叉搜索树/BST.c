#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

// 工具函数：创建一个新节点
BSTNode* CreateNode(int key) {
    BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// 1. 插入（返回更新后的子树根节点）
BSTNode* Insert(BSTNode *root, int key) {
    // TODO: 自己写
BSTNode*newNode=(BSTNode*)malloc(sizeof(BSTNode));
if(newNode==NULL){
perror("malloc failed");
exit(1);
}

newNode->left=NULL;
newNode->right=NULL;
newNode->data=key;

if(root==NULL)return newNode;

BSTNode*cur=root,*parent=NULL;
while(cur!=NULL)
{
parent=cur;
if(cur->data<key)
{
cur=cur->right;
}
else if(cur->data>key)
{
cur=cur->left;
}
else
{//已经存在这个值了
free(newNode);
return root;
}}

if(key>parent->data)
{
parent->right=newNode;
}else if(key<parent->data)
{
parent->left=newNode;
}

return root;
}



// 2. 查找（找到返回节点指针，找不到返回 NULL）
BSTNode* Search(BSTNode *root, int key) {
    // TODO: 自己写
    if(root==NULL)return NULL;
    BSTNode*cur=root;
    while(cur!=NULL)
    {
        if(cur->data<key)
        {
            cur=cur->right;
        }
        else if(cur->data>key)
        {
            cur=cur->left;
        }
        else{
            return cur;
        }
    }
    return NULL;
}

// 3. 中序遍历（用来验证结果是不是递增有序）
void InOrder(BSTNode *root) {
    if (root == NULL) return;
    InOrder(root->left);
    printf("%d ", root->data);
    InOrder(root->right);
}
BSTNode*FindMin(BSTNode*node)
{
    if(node==NULL)return NULL;
BSTNode*cur=node; 
    while(cur->left!=NULL)
    {
        cur=cur->left;
    }
    return cur;
}
BSTNode*DeleteNode(BSTNode*root,int key)
{
    if(root==NULL)return NULL;
    if(key>root->data)
    {
        root->right=DeleteNode(root->right,key);

    }else if(key<root->data)
    {
        root->left=DeleteNode(root->left,key);
    }
    else 
    {
        if(root->left==NULL&&root->right==NULL)
        {
            free(root);
            return NULL;
        }else if(root->left==NULL||root->right==NULL)
        {
            BSTNode*temp=root->left!=NULL?root->left:root->right;
            free(root);
            return temp;
        }
        else {
            BSTNode*minNode=FindMin(root->right);
            root->data=minNode->data;
            root->right=DeleteNode(root->right,minNode->data);
        }
    }
}

BSTNode*FinMin(BSTNode*node)
{
    if(node==NULL)return NULL;
    BSTNode*cur=node;
    while(cur->left!=NULL)
    {
        cur=cur->left;
    }
    return cur;
}

int main(void) {
    BSTNode *root = NULL;
    int nums[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nums) / sizeof(nums[0]);

    for (int i = 0; i < n; i++) {
        root = Insert(root, nums[i]);
    }

    printf("中序遍历结果: ");
    InOrder(root); // 预期: 20 30 40 50 60 70 80
    printf("\n");

    BSTNode *target = Search(root, 40);
    printf("查找 40: %s\n", target ? "找到了" : "没找到");

    return 0;
}