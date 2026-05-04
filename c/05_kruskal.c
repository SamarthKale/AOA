#include <stdio.h>

#define MAX 20
#define INF 999

int parent[MAX];

int find(int x)
{
    while (parent[x])
        x = parent[x];
    return x;
}

int main()
{
    int n, cost[MAX][MAX], i, j;
    int min, a, b, u, v, mincost = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");
    for (i = 1; i <= n; i++)
        for (j = 1; j <= n; j++)
        {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0)
                cost[i][j] = INF;
        }

    printf("\nEdges in MST:\n");

    while (1)
    {
        min = INF;

        // find minimum edge
        for (i = 1; i <= n; i++)
            for (j = 1; j <= n; j++)
                if (cost[i][j] < min)
                {
                    min = cost[i][j];
                    a = i;
                    b = j;
                }

        if (min == INF)
            break;

        u = find(a);
        v = find(b);

        // no cycle
        if (u != v)
        {
            parent[v] = u;
            printf("%d - %d = %d\n", a, b, min);
            mincost += min;
        }

        cost[a][b] = cost[b][a] = INF;
    }

    printf("\nMinimum cost = %d\n", mincost);
}