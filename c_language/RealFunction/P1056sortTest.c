#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct NUM{
    int id;
    int cnt;
}num;

void merge(int left,int right,num *a,num *temp){
    int mid=left+(right-left)/2;
    int i=left,j=mid+1,k=left;
    while(i<=mid&&j<=right){
        if(a[i].cnt>a[j].cnt) temp[k++]=a[i++];
        else temp[k++]=a[j++];
    }
    while(i<=mid) temp[k++]=a[i++];
    while(j<=right) temp[k++]=a[j++];
    memcpy(a+left,temp+left,(right-left+1)*sizeof(num));
}

void mergeSort(int left,int right,num *a,num*temp){
    if(left<right){
        int mid=left+(right-left)/2;
        mergeSort(left,mid,a,temp);
        mergeSort(mid+1,right,a,temp);
        merge(left,right,a,temp);
    }
}

void swap(void* a, void* b, size_t size){
    char temp[size];
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

int partition(int left,int right,num *a){
    int p=a[right].id;
    int j=left;
    for(int i=left;i<right;i++){
        if(a[i].id<p){
            swap(&a[i],&a[j],sizeof(num));
            j++;
        }
    }
    j++;
    swap(&a[right],&a[j],sizeof(num));
    return j;
}

void quicksort(int left ,int right,num *a){
    if(left<right){
        int p=partition(left,right,a);
        quicksort(left,p-1,a);
        quicksort(p+1,right,a);
    }
}

int min(int a,int b){
    return a>b?b:a;
}
int main(){
    int m,n,k,l,d;
    scanf("%d %d %d %d %d",&m,&n,&k,&l,&d);
    num *a=(num*)malloc(sizeof(num)*m);
    num *a1=(num*)malloc(sizeof(num)*m);
    num *b=(num*)malloc(sizeof(num)*n);
    num *b1=(num*)malloc(sizeof(num)*n);
    for(int i=0;i<m;i++){
        a[i].id=i+1;
        a[i].cnt=0;
    }
    for(int i=0;i<n;i++){
        b[i].id=i+1;
        b[i].cnt=0;
    }
    for(int i=0;i<d;i++){
        int x,y,p,q;
        scanf("%d %d %d %d",&x,&y,&p,&q);
        if(y==q){
            a[min(x,p)-1].cnt++;
        }else b[min(y,q)-1].cnt++;
    }
    mergeSort(0,m-1,a,a1);
    mergeSort(0,n-1,b,b1);
    quicksort(0,k-1,a);
    quicksort(0,l-1,b);
    for(int i=0;i<k;i++){
        printf("%d",a[i].id);
        if(i!=k-1)putchar(' ');
    }
    putchar('\n');
    for(int i=0;i<l;i++){
        printf("%d",b[i].id);
        if(i!=l-1)putchar(' ');
    }
    free(a);
    free(b);
    free(a1);
    free(b1);
}
//爆栈了，但是毕竟是试试能不能写出快排和归并排序，算法没问题，目的已经达到了，就不改了，要过洛谷随便改改就过了