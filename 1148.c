#include <stdio.h>

#define INF 1000000000
#define MAX 505

int adj[MAX][MAX];
int dist[MAX];
int visited[MAX];

int dijkstra(int n, int start, int end) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[start] = 0;

    for (int i = 1; i <= n; i++) {
        int u = -1;
        int min_d = INF;
        for (int j = 1; j <= n; j++) {
            if (!visited[j] && dist[j] < min_d) {
                min_d = dist[j];
                u = j;
            }
        }

        if (u == -1 || u == end) {
            break;
        }

        visited[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (!visited[v] && adj[u][v] != INF && dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
            }
        }
    }

    return dist[end];
}

int main() {
    int n, e, x, y, h, k, o, d;

    while (scanf("%d %d", &n, &e) == 2 && (n != 0 || e != 0)) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                adj[i][j] = INF;
            }
        }

        for (int i = 0; i < e; i++) {
            scanf("%d %d %d", &x, &y, &h);
            if (adj[y][x] != INF) {
                adj[x][y] = 0;
                adj[y][x] = 0;
            } else {
                adj[x][y] = h;
            }
        }

        scanf("%d", &k);
        for (int i = 0; i < k; i++) {
            scanf("%d %d", &o, &d);
            int ans = dijkstra(n, o, d);
            if (ans == INF) {
                printf("Nao e possivel entregar a carta\n");
            } else {
                printf("%d\n", ans);
            }
        }
        printf("\n");
    }

    return 0;
}
