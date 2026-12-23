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

void InsertionSort(int *destination,int amount){//n^2 stable
    for(int i=1;i<amount;i++){
        for(int j=0;j<i;j++){
            if(destination[i]<destination[j]){
                int temp=destination[i];
                for(int k=i;k>j;k--){
                    destination[k]=destination[k-1];
                }
                destination[j]=temp;
                break;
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

int partition(int *a, int left, int right){
    int pivot = a[right];
    int i = left - 1;
    for(int j = left; j < right; j++){
        if(a[j] <= pivot){
            i++;
            swap(&a[i],&a[j]);
        }
    }
    i++;
    swap(&a[i],&a[right]);
    return i;
}

void quickSort(int *a, int left, int right){
    if(left < right){
        int p = partition(a, left, right);
        quickSort(a, left, p - 1);
        quickSort(a, p + 1, right);
    }
}


