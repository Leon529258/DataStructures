#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stdio.h>
#include <stdlib.h>

typedef char BTDataType;

typedef struct TreeNode {
    BTDataType data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// 1. 创建单个节点
TreeNode* CreateNode(BTDataType val);

// 2. 销毁整棵树（注意用后序）
void DestroyTree(TreeNode* root);

// 3. 三大递归遍历（DFS）
void PreOrder(TreeNode* root);   // 前序：根 -> 左 -> 右
void InOrder(TreeNode* root);    // 中序：左 -> 根 -> 右
void PostOrder(TreeNode* root);  // 后序：左 -> 右 -> 根

// 4. 层序遍历（BFS，用队列实现）
void LevelOrder(TreeNode* root);

// 5. 基础属性计算（练递归）
int TreeSize(TreeNode* root);       // 节点总数
int TreeLeafSize(TreeNode* root);   // 叶子节点数
int TreeHeight(TreeNode* root);     // 树高/深度

#endif