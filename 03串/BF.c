#include<stdio.h>
#include<string.h>
int BF(const char *s,const char *t)
{
    if(s==NULL||t==NULL)return -1;
    int m=strlen(s);
    int n=strlen(t);
    int i=0,j=0;
    while(i<m&&j<n)
    {
        if(s[i]==t[j])
        {
            i++;
            j++;
        }else{
            i=i-j+1;
            j=0;
        }
    }

    if(j==n)
    {
        return i-j;
    }
        return -1;
}

int main(void) {

const char* s = "ababcabcacbab";

const char* t = "abcac";



int pos = BF(s, t);

printf("匹配位置: %d\n", pos); // 预期输出: 5



return 0;

}