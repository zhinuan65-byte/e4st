#include <stdlib.h>

int LIS(int* destination,int amount){//n^2
    if(amount==0)return 0;
    int *length=(int*)malloc(sizeof(int)*amount);
    for(int i=0;i<amount;i++){
        length[i]=1;
    }
    int max=0;
    for(int i=1;i<amount;i++){
        for(int j=0;j<i;j++){
            if(destination[i]>destination[j]&&length[i]<=length[j]){
                length[i]=length[j]+1;
            }
        }
    }
    for(int i=0;i<amount;i++){
        max=length[i]>max?length[i]:max;
    }
    free(length);
    return max;
}

int bin_search(int* a, int n, int goal){
    int lo=0, hi=n-1;
    while(lo<=hi){
        int mid=lo+(hi-lo)/2;
        if(a[mid]==goal) return mid;
        if(a[mid]<goal) lo=mid+1;
        else hi=mid-1;
    }
    return -1;
}

int lower_bound(int* a, int n, int goal){
    int lo=0, hi=n;
    while(lo<hi){
        int mid=lo+(hi-lo)/2;
        if(a[mid]<goal) lo=mid+1;
        else hi=mid;
    }
    return lo;
}

int upper_bound(int* a, int n, int goal){
    int lo=0, hi=n;
    while(lo<hi){
        int mid=lo+(hi-lo)/2;
        if(a[mid]<=goal) lo=mid+1;
        else hi=mid;
    }
    return lo;
}

int LIS_nlogn(int* destination, int amount){
    if(amount<=0) return 0;
    int* len=(int*)malloc(sizeof(int)*amount);
    int lens=1;
    len[0]=destination[0];
    for(int i=1;i<amount;i++){
        int pos=lower_bound(len,lens,destination[i]);
        len[pos]=destination[i];
        if(pos==lens) lens++;
    }
    free(len);
    return lens;
}
