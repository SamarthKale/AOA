#include <stdio.h>
#define INF 99999
#define MAX 20

int main() {
    int n;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    int dist[MAX][MAX], next[MAX][MAX];

    printf("Enter adjacency matrix:\n");
    printf("(Enter %d for no edge)\n", INF);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &dist[i][j]);

            if (i == j)
                next[i][j] = -1;
            else if (dist[i][j] != INF)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][j] > dist[i][k] + dist[k][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }

    printf("\nShortest Distance Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }

    printf("\nShortest paths between all pairs:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                printf("\nPath from %d to %d: ", i, j);

                if (next[i][j] == -1) {
                    printf("No path");
                    continue;
                }

                int u = i;
                printf("%d", u);

                while (u != j) {
                    u = next[u][j];
                    printf(" -> %d", u);
                }

                printf("  (Cost: %d)", dist[i][j]);
            }
        }
    }

    return 0;
}
