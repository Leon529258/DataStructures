#include <stdio.h>

#define MAXN 100

int parent[MAXN]; // 存放每个人的直接上级

// 1. 初始化：n 个人（编号 1 ~ n），每人先自己当自己老大
void Init(int n) {
    // TODO: 自己写
    for(int i=1;i<=n;i++)
    {
        parent[i]=i;
    }
}

// 2. 查老大（带路径压缩）：返回 x 所在帮派的总老大
int Find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = Find(parent[x]); // 回来时顺手让沿途小弟直接认总老大
}

// 3. 合并：把 x 和 y 所在的两个帮派合并
void Union(int x, int y) {
    // TODO: 自己写
        
    int rootX=Find(x),rootY=Find(y);
    if(rootX==rootY)return ;
    parent[rootX] = rootY;
}

int main(void) {
    Init(6);
    Union(1, 2);
    Union(2, 3);
    Union(4, 5);

    printf("1和3是不是一伙的: %d\n", Find(1) == Find(3)); // 预期 1
    printf("1和5是不是一伙的: %d\n", Find(1) == Find(5)); // 预期 0

    Union(3, 5);
    printf("合并3和5后，1和5是不是一伙的: %d\n", Find(1) == Find(5)); // 预期 1
    return 0;
}