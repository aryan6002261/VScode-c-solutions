#include <stdio.h>

int a[20][20], visited[20];
int queue[100];
int front = 0, rear = -1;

void BFS(int n, int start) {
    visited[start] = 1;
    queue[++rear] = start;

    while(front <= rear) {
        int v = queue[front++];

        printf("%d ", v);

        for(int i = 0; i < n; i++) {
            if(a[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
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

    printf("BFS: ");
    BFS(n, start);

    return 0;
}