#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void getNext(const char *t,int *next,int m)
{
    next[0]=0;
    int j=0;
    for(int i=1;i<m;i++)
    {
        while(j>0&&t[i]!=t[j])
        {
            j=next[j-1];
        }
        if(t[i]==t[j])
        {
            j++;
        }
        next[i]=j;
    }
}

int KMP(const char *s,const char*t)
{
    if(s==NULL||t==NULL)return -1;

    int m=strlen(s);
    int n=strlen(t);
    if(n==0)return 0;
    int *next=(int*)malloc(sizeof(int)*n);
    if(next==NULL)return -1;

    getNext(t,next,n);

    int j=0;
    for(int i=0;i<m;i++)
    {
        while(j>0&&s[i]!=t[j])
        {
            j=next[j-1];
        }
        if(s[i]==t[j])
        {
            j++;
        }
        if(j==n)
        {
            free(next);
            return i-n+1;
        }
    }
    free(next);
    return  -1;
}
int main(void) {
    const char* s = "ababcabcacbab";
    const char* t = "abcac";

    int pos = KMP(s, t);
    printf("匹配位置: %d\n", pos); // 预期输出: 5

    return 0;
}