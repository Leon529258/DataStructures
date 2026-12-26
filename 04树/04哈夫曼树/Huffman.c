#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

typedef struct HuffmanNode
{
    int weight;
    int parent;
    int left;
    int right;
}HuffmanNode;

void SelectTwoMin(HuffmanNode ht[],int end,int *s1,int *s2)
{
    int min1=INT_MAX,min2=INT_MAX;
    *s1=0;
    *s2=0;
    for(int i=1;i<=end;i++)
    {
        if(ht[i].parent!=0)continue;
        if(ht[i].weight<min1)
        {
            min2=min1;
            *s2=*s1;
            min1=ht[i].weight;
            *s1=i;
        }else if(ht[i].weight<min2)
        {
            min2 = ht[i].weight;
             *s2 = i;
        }
    }
}

void BuildHuffman(HuffmanNode ht[],int weights[],int n)
{
    for(int i=1;i<=n;i++)
    {
        ht[i].weight=weights[i-1];
        ht[i].parent = 0;
ht[i].left = 0;
ht[i].right = 0;
    }
    for(int i=n+1;i<=2*n-1;i++)
    {
        ht[i].weight = 0;
    ht[i].parent = 0;
    ht[i].left = 0;
    ht[i].right = 0;
    }
    for(int i=n+1;i<=2*n-1;i++)
    {
        int s1 = 0, s2 = 0;
        SelectTwoMin(ht,i-1,&s1,&s2);
        ht[s1].parent=i;
        ht[s2].parent=i;
        ht[i].left=s1;
        ht[i].right=s2;
        ht[i].weight=ht[s1].weight+ht[s2].weight;
    }
}

int CalcWPL(HuffmanNode ht[], int n)
{
   int wpl=0;
   for(int i=1;i<=n;i++)
   {
    int depth=0,cur=i;
    while(ht[cur].parent!=0)
    {
        depth++;
        cur=ht[cur].parent;
    }
    wpl+=ht[i].weight*depth;
   }
   return wpl;
}

void PrintHuffmanCodes(HuffmanNode ht[],int n)
{
    for (int i = 1; i <= n; i++)
    {
        char code[100];
        int start=99;
        code[start]='\0';
        int cur=i;
        int p=ht[cur].parent;
        while(p!=0)
        {
            start--;
            if(ht[p].left==cur)
            {
                code[start]='0';
            }else{
                code[start]='1';
            }
            cur=p;
            p=ht[cur].parent;
        }
        printf("权值 %d 的编码: %s\n", ht[i].weight, &code[start]);
    }
}

int main(void)
{
    int weights[]={5,7,2,4};
    int n=sizeof(weights)/sizeof(weights[0]);
    int totalNodes=2*n-1;

    HuffmanNode*ht=(HuffmanNode*)malloc((totalNodes+1)*sizeof(HuffmanNode));
    if(ht==NULL)
    {
        perror("malloc failed");
        exit(1);
    }
    BuildHuffman(ht,weights,n);

    printf("下标\t权值\t父节点\t左孩子\t右孩子\n");
    for(int i=0;i<totalNodes;i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\n", i, ht[i].weight, ht[i].parent, ht[i].left, ht[i].right);
    }
    printf("\n总 WPL = %d\n", CalcWPL(ht, n));
    PrintHuffmanCodes(ht, n);

    free(ht);
    return 0;
}