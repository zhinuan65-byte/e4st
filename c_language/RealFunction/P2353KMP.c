#include <stdio.h>
#include <string.h>
#define N 1000005

void BuildNext(const char* pattern,int* next){
    next[0]=0;
    int n=strlen(pattern);
    for(int i=1,j=0;i<n;i++){
        while(j!=0&&pattern[i]!=pattern[j]){
            j=next[j-1];
            
        }
        if(pattern[i]==pattern[j]){
            j++;
        }
        next[i]=j;
    }
}

int KMP(const char* text,const char* pattern,int l,int r){
    int n=strlen(pattern);
    int next[N],cnt=0;
    BuildNext(pattern,next);
    for(int i=l-1,j=0;i<=r-1;i++){
        while(j!=0&&text[i]!=pattern[j]){
            j=next[j-1];
            
        }
        if(text[i]==pattern[j]){
            j++;
        }
        if(j==n){
            cnt++;
            j=next[j-1];
        }
    }
    return cnt;
}

int main(){
    int m,q;
    scanf("%d %d", &m,&q);
    char text[N];
    scanf("%s",text);
    char ques[10][N];
    for(int i=0;i<m;i++){
        scanf("%s",ques[i]);
    }
    for(int i=0;i<q;i++){
        int sum=0;
        int l,r;
        scanf("%d %d",&l,&r);
        for(int j=0;j<m;j++){
            sum+=KMP(text,ques[j],l,r);
        }
        printf("%d\n",sum);
    }
    
}