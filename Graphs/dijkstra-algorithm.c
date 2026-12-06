#include <stdio.h>

#define INF 99999

int main() {
    int n, a[20][20];
    int dist[20], visited[20] = {0};
    int source;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter weighted adjacency matrix (0 = no edge):\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);

            if(i != j && a[i][j] == 0)
                a[i][j] = INF;
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &source);

    for(int i = 0; i < n; i++)
        dist[i] = INF;

    dist[source] = 0;

    for(int count = 0; count < n; count++) {

        int min = INF, u = -1;

        for(int i = 0; i < n; i++) {
            if(!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(int v = 0; v < n; v++) {
            if(!visited[v] &&
               a[u][v] != INF &&
               dist[u] + a[u][v] < dist[v]) {

                dist[v] = dist[u] + a[u][v];
            }
        }
    }

    printf("\nShortest Distances:\n");

    for(int i = 0; i < n; i++) {
        if(dist[i] == INF)
            printf("%d : INF\n", i);
        else
            printf("%d : %d\n", i, dist[i]);
    }

    return 0;
}