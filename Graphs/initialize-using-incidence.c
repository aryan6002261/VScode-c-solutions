#include <stdio.h>

int main() {
    int n, e;
    int a[20][20] = {0};

    int u, v;

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    printf("Enter edges (u v):\n");

    for(int j = 0; j < e; j++) {
        scanf("%d%d", &u, &v);

        a[u][j] = 1;
        a[v][j] = 1;
    }

    printf("\nIncidence Matrix:\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < e; j++)
            printf("%d ", a[i][j]);

        printf("\n");
    }

    return 0;
}