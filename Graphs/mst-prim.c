#include <stdio.h>

#define INF 99999

int main() {
    int n;
    int a[20][20];
    int visited[20] = {0};

    int edges = 0, mincost = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 for no edge):\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);

            if(i != j && a[i][j] == 0)
                a[i][j] = INF;
        }
    }

    visited[0] = 1;

    printf("\nEdges in MST:\n");

    while(edges < n-1) {
        int min = INF;
        int u = -1, v = -1;

        for(int i = 0; i < n; i++) {
            if(visited[i]) {
                for(int j = 0; j < n; j++) {
                    if(!visited[j] && a[i][j] < min) {
                        min = a[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        if(u == -1) {
            printf("Graph is disconnected\n");
            return 0;
        }

        printf("%d - %d : %d\n", u, v, min);

        visited[v] = 1;
        mincost += min;
        edges++;
    }

    printf("Minimum Cost = %d", mincost);

    return 0;
}