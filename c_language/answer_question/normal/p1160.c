#include <stdio.h>

#define MAXN 100005

int L[MAXN], R[MAXN];
int inQueue[MAXN];  // 标记该编号是否还在队列中

int main() {
    int n;
    scanf("%d", &n);

    // 初始化：1号入队
    L[1] = 0;
    R[1] = 0;
    inQueue[1] = 1;
    int head = 1, tail = 1;  // 记录队头和队尾

    // 2~N号依次入队
    for (int i = 2; i <= n; i++) {
        int k, p;
        scanf("%d %d", &k, &p);

        L[i] = 0; R[i] = 0;
        inQueue[i] = 1;

        if (p == 0) {  // 插到k的左边
            L[i] = L[k];
            R[i] = k;
            if (L[k] != 0) {
                R[L[k]] = i;
            } else {
                head = i;  // k原来是队头，更新队头
            }
            L[k] = i;
        } else {         // 插到k的右边
            R[i] = R[k];
            L[i] = k;
            if (R[k] != 0) {
                L[R[k]] = i;
            } else {
                tail = i;  // k原来是队尾，更新队尾
            }
            R[k] = i;
        }
    }

    // 删除M个同学
    int m;
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        int x;
        scanf("%d", &x);
        if (!inQueue[x]) continue;  // 已不在队列，忽略

        int l = L[x], r = R[x];
        if (l != 0) R[l] = r;
        else head = r;              // 删的是队头
        if (r != 0) L[r] = l;
        else tail = l;              // 删的是队尾

        inQueue[x] = 0;  // 标记出队
        L[x] = R[x] = 0;
    }

    // 从左到右输出
    int first = 1;
    for (int cur = head; cur != 0; cur = R[cur]) {
        if (!first) printf(" ");
        printf("%d", cur);
        first = 0;
    }
    printf("\n");

    return 0;
}