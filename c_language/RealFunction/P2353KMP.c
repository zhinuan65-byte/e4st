#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXT 1000005

/* 前缀函数（next，前缀函数版） */
void BuildNext(const char* p,int n,int* nxt){
    nxt[0]=0;
    for(int i=1,j=0;i<n;i++){
        while(j!=0&&p[i]!=p[j])j=nxt[j-1];
        if(p[i]==p[j])j++;
        nxt[i]=j;
    }
}

char text[MAXT];
int tlen;
char **pat;      /* 模式串 */
int  *plen;      /* 各模式串长度 */
int **pre;       /* pre[j][k] = 模式串j起点落在[0,k-1]的匹配数, 长 tlen+1 */

int main(void){
    int m,q;
    if(scanf("%d%d",&m,&q)!=2)return 0;
    scanf("%s",text); tlen=strlen(text);

    pat =(char**)malloc(m*sizeof(char*));
    plen=(int*)  malloc(m*sizeof(int));
    pre =(int**) malloc(m*sizeof(int*));

    for(int i=0;i<m;i++){
        char buf[MAXT]; scanf("%s",buf);
        int n=strlen(buf);
        plen[i]=n;
        pat[i]=(char*)malloc(n+1); strcpy(pat[i],buf);

        pre[i]=(int*)calloc(tlen+1,sizeof(int));   // 先当"起点计数", 后转前缀和
        if(n>0 && n<=tlen){
            int *nxt=(int*)malloc((n+1)*sizeof(int));
            BuildNext(buf,n,nxt);
            /* 扫一遍text, 命中则在"起点+1"处+1 */
            for(int idx=0,j=0; idx<tlen; idx++){
                while(j!=0 && text[idx]!=buf[j]) j=nxt[j-1];
                if(text[idx]==buf[j]) j++;
                if(j==n){ int s=idx-n+1; pre[i][s+1]++; j=nxt[j-1]; }
            }
            free(nxt);
        }
        /* 原地转前缀和: pre[i][k] = 起点在[0,k-1]的累计 */
        for(int k=1;k<=tlen;k++) pre[i][k]+=pre[i][k-1];
    }

    while(q--){
        int l,r; scanf("%d%d",&l,&r);   /* 1-based 闭区间 */
        long long sum=0;
        for(int j=0;j<m;j++){
            int L=l-1, R=r-plen[j];      /* 起点范围[L,R], 0-based */
            if(L>R) continue;
            if(L<0) L=0;
            if(R>tlen-1) R=tlen-1;
            sum += pre[j][R+1] - pre[j][L];   /* O(1) 查询 */
        }
        printf("%lld\n",sum);
    }

    for(int i=0;i<m;i++){ free(pat[i]); free(pre[i]); }
    free(pat); free(plen); free(pre);
    return 0;
}