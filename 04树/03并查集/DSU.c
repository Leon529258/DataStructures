#include<stdio.h>
#define MAX_SIZE 100

int size[MAX_SIZE];
int parent[MAX_SIZE];
void InitSet(int n)
{
    for(int i=0;i<n;i++)
    {
        parent[i]=i;
    }
}

int Find(int x)
{
   if(parent[x]!=x)
   {
    parent[x]=Find(parent[x]);
   }
   return parent[x];
}


void Union(int x,int y)
{
    int rootX=Find(x);
    int rootY=Find(y);
    if(rootX==rootY)
    {
        return;
    }


    //加入按大小开发，让小树挂到大树上
    if(size[rootX]<size[rootY])
    {
        parent[rootX]=rootY;
        size[rootY]+=size[rootX];
    }else{
        parent[rootY]=rootX;
        size[rootX]+=size[rootY];
    }
}

int main() {
    InitSet(5);

    Union(1, 2);
    Union(3, 4);
    Union(2, 3);

    printf("%d\n", Find(1));
    printf("%d\n", Find(4));

    return 0;
}