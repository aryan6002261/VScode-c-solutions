#include <stdio.h>

int main() {
    int n, e;
    int a[20][20] = {0};
    int u, v;

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    printf("Enter edges (u v):\n");

    for(int i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);

        a[u][v] = 1;
        a[v][u] = 1;
    }

    printf("\nAdjacency Matrix:\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++)
            printf("%d ", a[i][j]);

        printf("\n");
    }

    return 0;
}