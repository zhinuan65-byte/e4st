#include <stdio.h>
#include <string.h>


#if 1
int g[21][21];
int vis[21];
int n, m, ans;

void dfs(int u, int len) {
    if (len > ans) ans = len;
    for (int v = 1; v <= n; v++) {
        if (g[u][v] && !vis[v]) {
            vis[v] = 1;
            dfs(v, len + g[u][v]);
            vis[v] = 0;
        }
    }
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {//邻接矩阵存图
        int a, b, w;
        scanf("%d%d%d", &a, &b, &w);
        g[a][b] = g[b][a] = w;
    }
    for (int i = 1; i <= n; i++) {
        memset(vis, 0, sizeof(vis));
        vis[i] = 1;
        dfs(i, 0);
    }
    printf("%d", ans);
    return 0;
}

#elif 0

typedef struct node {
    int adjvex;           // 邻接点编号
    int weight;           // 边权
    struct node* next;    // 下一个边结点
} JD;

typedef struct {
    JD* firstarc;         // 表头：指向第一条边
} TD;

TD AdjList[21];           // 顶点编号 1~20
int vis[21];              // 访问标记
int ans = 0;              // 全局最长路程

// DFS回溯：u当前点，cur_len已走长度
void dfs(int u, int cur_len) {
    if (cur_len > ans) ans = cur_len;   // 更新最大值
    JD* p = AdjList[u].firstarc;        // 遍历u的所有邻接边
    while (p) {
        int v = p->adjvex;
        if (!vis[v]) {                  // 没走过的点才能去
            vis[v] = 1;                 // 标记
            dfs(v, cur_len + p->weight);// 递归（距离值传递，自动回退）
            vis[v] = 0;                 // 回溯：还原现场
        }
        p = p->next;
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    
    // 1. 初始化表头
    for (int i = 1; i <= n; i++) {
        AdjList[i].firstarc = NULL;
    }
    
    // 2. 邻接表存图（无向图，头插法，每条边建两个结点）
    for (int i = 0; i < m; i++) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        
        // a -> b
        JD* c1 = (JD*)malloc(sizeof(JD));
        c1->adjvex = b;
        c1->weight = w;
        c1->next = AdjList[a].firstarc;  // 头插：指向原第一条
        AdjList[a].firstarc = c1;        // 表头指向新结点
        
        // b -> a（无向图反向边）
        JD* c2 = (JD*)malloc(sizeof(JD));
        c2->adjvex = a;
        c2->weight = w;
        c2->next = AdjList[b].firstarc;
        AdjList[b].firstarc = c2;
    }
    
    // 3. 任意点都能当起点，每个点都跑一次DFS
    for (int i = 1; i <= n; i++) {
        memset(vis, 0, sizeof(vis));    // 每次清空标记
        vis[i] = 1;                     // 起点已访问
        dfs(i, 0);                      // 从i出发，初始长度0
    }
    
    printf("%d\n", ans);
    
    // 4. 释放内存（好习惯）
    for (int i = 1; i <= n; i++) {
        JD* p = AdjList[i].firstarc;
        while (p) {
            JD* t = p;
            p = p->next;
            free(t);
        }
    }
    
    return 0;
}

#endif