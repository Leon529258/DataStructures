#include <stdio.h>
#include <stdlib.h>

typedef struct AVLNode {
    int data;
    struct AVLNode *left;
    struct AVLNode *right;
    int height; // 节点高度（空树高度规定为 0，叶子节点为 1）
} AVLNode;

// --- 工具函数（已为你写好）---
int GetHeight(AVLNode *node) {
    return node == NULL ? 0 : node->height;
}

int Max(int a, int b) {
    return a > b ? a : b;
}

// 平衡因子 = 左子树高度 - 右子树高度
int GetBalance(AVLNode *node) {
    if (node == NULL) return 0;
    return GetHeight(node->left) - GetHeight(node->right);
}

AVLNode* CreateNode(int key) {
    AVLNode *node = (AVLNode *)malloc(sizeof(AVLNode));
    if (node == NULL) {
        perror("malloc failed");
        exit(1);
    }
    node->data = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1; // 新插入的叶子节点高度为 1
    return node;
}

// --- 核心函数（留给你自己手敲）---

// 1. 右旋（处理 LL 型失衡）：y 是失衡节点，x 是 y 的左孩子
AVLNode* RightRotate(AVLNode *y) {
    // TODO: 自己写
    // 提示步骤：
    // (1) 保存 x = y->left，以及可能会被过继的 T2 = x->right
    // (2) 执行旋转指针修改
    // (3) 更新高度（注意顺序：先更新掉下去的 y，再更新升上来的 x！）
    // (4) 返回新根 x
    AVLNode*x=y->left,*temp=x->right;
    x->right=y;
    y->left=temp;
    y->height=1+Max((GetHeight(y->left)),(GetHeight(y->right)));
    x->height=1+Max(GetHeight(x->left),GetHeight(x->right));
    return x;
}

// 2. 左旋（处理 RR 型失衡）：x 是失衡节点，y 是 x 的右孩子
AVLNode* LeftRotate(AVLNode *x) {
    // TODO: 自己写
    // 提示步骤：和右旋完全镜像对称
    AVLNode*y=x->right,*temp=y->left;
    y->left=x;
    x->right=temp; 
    x->height=1+Max(GetHeight(x->left),GetHeight(x->right));
    y->height=1+Max((GetHeight(y->left)),(GetHeight(y->right)));
        return y;
}

// 3. 插入（递归版，方便回溯时顺手检查并旋转）
AVLNode* Insert(AVLNode *root, int key) {
    // 第一步：和普通 BST 一模一样的递归插入
    if (root == NULL) return CreateNode(key);

    if (key < root->data) {
        root->left = Insert(root->left, key);
    } else if (key > root->data) {
        root->right = Insert(root->right, key);
    } else {
        return root; // 不允许重复值
    }

    // 第二步：更新当前节点的高度
    root->height = 1 + Max(GetHeight(root->left), GetHeight(root->right));

    // 第三步：算平衡因子，判断 4 种失衡类型并旋转
    int balance = GetBalance(root);

    // TODO: 自己补齐下面 4 种情况
    // (1) LL 型: balance > 1 且 key < root->left->data  -> 右旋
    if(balance>1&&key<root->left->data)
    {
        root=RightRotate(root);
        
    }else
    // (2) RR 型: balance < -1 且 key > root->right->data -> 左旋
    if(balance<-1&&key>root->right->data)
    {
        root=LeftRotate(root);
     
    }else
    // (3) LR 型: balance > 1 且 key > root->left->data  -> 先左旋左孩子，再右旋自己
    if(balance>1&&key>root->left->data)
    {
        root->left=LeftRotate(root->left);
        root=RightRotate(root);
       
    }else
    // (4) RL 型: balance < -1 且 key < root->right->data -> 先右旋右孩子，再左旋自己
if(balance<-1&&key<root->right->data){
    root->right=RightRotate(root->right);
    root=LeftRotate(root);
}

    return root;
}

// --- 验证函数 ---
void InOrder(AVLNode *root) {
    if (root == NULL) return;
    InOrder(root->left);
    printf("%d ", root->data);
    InOrder(root->right);
}

void PreOrder(AVLNode *root) {
    if (root == NULL) return;
    printf("%d(h=%d) ", root->data, root->height);
    PreOrder(root->left);
    PreOrder(root->right);
}

int main(void) {
    AVLNode *root = NULL;
    // 这组测试数据会触发多次旋转（含 RR、LL、RL、LR）
    int nums[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(nums) / sizeof(nums[0]);

    for (int i = 0; i < n; i++) {
        root = Insert(root, nums[i]);
    }

    // 预期中序遍历（依然严格递增）: 10 20 25 30 40 50
    printf("中序遍历: ");
    InOrder(root);
    printf("\n");

    // 预期前序遍历（根节点应该是 30，高度为 3，说明确实被扳平了！）
    // 预期: 30(h=3) 20(h=2) 10(h=1) 25(h=1) 40(h=2) 50(h=1)
    printf("前序遍历(验证结构): ");
    PreOrder(root);
    printf("\n");

    return 0;
}