#include <stdio.h>

int a[20][20], visited[20];

void DFS(int v, int n) {
    visited[v] = 1;

    printf("%d ", v);

    for(int i = 0; i < n; i++) {
        if(a[v][i] == 1 && !visited[i])
            DFS(i, n);
    }
}

int main() {
    int n, e, u, v, start;

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    for(int i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);
        a[u][v] = 1;
        a[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    printf("DFS: ");
    DFS(start, n);

    return 0;
}