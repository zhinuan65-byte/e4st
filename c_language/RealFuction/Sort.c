#include <stdio.h>

void swap(int*a,int*b){
    int t=*a;
    *a=*b;
    *b=t;
}
void SelectionSort(int *destination,int amount){//n^2 unstable
    for(int i=0;i<amount;i++){
        int min=destination[i];
        int index=i;
        for(int j=i;j<amount;j++){
            if(destination[j]<min){
                min=destination[j];
                index=j;
            }
        }
        swap(&destination[i],&destination[index]);
    }
}

void BubbleSort(int *destination,int amount){//n^2 stable
    for(int i=0;i<amount;i++){
        for(int j=0;j+1<amount-i;j++){
            if(destination[j]>destination[j+1]){
                swap(&destination[j],&destination[j+1]);
            }
        }
    }
}
