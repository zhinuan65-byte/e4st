#include <stdio.h>
#include <string.h>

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

