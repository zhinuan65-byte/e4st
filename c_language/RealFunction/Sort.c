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


void merge(int a[], int temp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; i++) a[i] = temp[i];
}

void mergeSort(int a[], int temp[], int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(a, temp, left, mid);
    mergeSort(a, temp, mid + 1, right);
    merge(a, temp, left, mid, right);
}
