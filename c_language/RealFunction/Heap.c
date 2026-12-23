#include <stdio.h>
long long heap[1000005];
long long size=0;
void swap(long long *a,long long*b){
	long long t=*a;
	*a=*b;
	*b=t;
}

void up(long long i){
	while(i>1){
		if(heap[i]<heap[i/2]){
			swap(&heap[i],&heap[i/2]);
			i/=2;
		}else break;
	}
}

void down(long long i){
	while(1){
		long long l=2*i;
		long long r=2*i+1;
		long long smallest=i;
		if(l<=size&&heap[l]<heap[smallest])smallest=l;
		if(r<=size&&heap[r]<heap[smallest])smallest=r;
		if(smallest!=i){
			swap(&heap[smallest],&heap[i]);
			i=smallest;
		}else break;
	}
}

void push(long long x){
	heap[++size]=x;
	up(size);
}

void pop(){
	heap[1]=heap[size--];
	down(1);
}

void top(){
	printf("%lld\n",heap[1]);
}