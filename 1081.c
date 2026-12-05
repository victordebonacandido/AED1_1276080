#include <stdio.h>
#include <string.h>

void dfs(int u, int depth, int v_count, int adj[20][20], int vis[20], int *printed) {
    vis[u] = 1;
    for (int v = 0; v < v_count; v++) {
        if (adj[u][v]) {
            *printed = 1;
            for (int i = 0; i < depth * 2; i++) {
                putchar(' ');
            }
            if (!vis[v]) {
                printf("%d-%d pathR(G,%d)\n", u, v, v);
                dfs(v, depth + 1, v_count, adj, vis, printed);
            } else {
                printf("%d-%d\n", u, v);
            }
        }
    }
}

int main() {
    int n, v_count, e, u, v;
    int adj[20][20];
    int vis[20];

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    for (int caso = 1; caso <= n; caso++) {
        scanf("%d %d", &v_count, &e);
        memset(adj, 0, sizeof(adj));
        memset(vis, 0, sizeof(vis));

        for (int i = 0; i < e; i++) {
            scanf("%d %d", &u, &v);
            adj[u][v] = 1;
        }

        printf("Caso %d:\n", caso);

        for (int i = 0; i < v_count; i++) {
            if (!vis[i]) {
                int printed = 0;
                dfs(i, 1, v_count, adj, vis, &printed);
                if (printed) {
                    putchar('\n');
                }
            }
        }
    }

    return 0;
}
