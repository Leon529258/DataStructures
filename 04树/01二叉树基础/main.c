#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
#include "BinaryTree.h"
int main(void) {
    // 1. 创建 A~G 共 7 个节点
    TreeNode* A = CreateNode('A');
    TreeNode* B = CreateNode('B');
    TreeNode* C = CreateNode('C');
    TreeNode* D = CreateNode('D');
    TreeNode* E = CreateNode('E');
    TreeNode* F = CreateNode('F');
    TreeNode* G = CreateNode('G');

    // 2. 手动连接成满二叉树
    A->left = B;
    A->right = C;
    B->left = D;
    B->right = E;
    C->left = F;
    C->right = G;

    // 3. 测试四大遍历（如果 visit 改成了 printf("%c ", node->data); 就会排成一行）
    printf("前序遍历: ");
    PreOrder(A);
    printf("\n");

    printf("中序遍历: ");
    InOrder(A);
    printf("\n");

    printf("后序遍历: ");
    PostOrder(A);
    printf("\n");

    printf("层序遍历: ");
    LevelOrder(A);
    printf("\n");

    // 4. 测试基础属性
    printf("节点总数: %d\n", TreeSize(A));      // 预期: 7
    printf("叶子节点数: %d\n", TreeLeafSize(A)); // 预期: 4
    printf("树高: %d\n", TreeHeight(A));         // 预期: 3

    // 5. 释放整棵树
    DestroyTree(A);
    A = NULL;

    return 0;
}