#include <stdio.h>
#include <stdlib.h>

struct Edge {
    int u, v, w;
};

int parent[100];

int find(int x) {
    if(parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unionSet(int a, int b) {
    int x = find(a);
    int y = find(b);

    parent[x] = y;
}

int compare(const void *a, const void *b) {
    struct Edge *x = (struct Edge*)a;
    struct Edge *y = (struct Edge*)b;

    return x->w - y->w;
}

int main() {
    int n, e, cost = 0, count = 0;

    struct Edge edges[200];

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    for(int i = 0; i < e; i++) {
        scanf("%d%d%d",
              &edges[i].u,
              &edges[i].v,
              &edges[i].w);
    }

    for(int i = 0; i < n; i++)
        parent[i] = i;

    qsort(edges, e, sizeof(struct Edge), compare);

    printf("\nMST Edges:\n");

    for(int i = 0; i < e && count < n-1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if(find(u) != find(v)) {
            printf("%d - %d : %d\n",
                   u, v, edges[i].w);

            unionSet(u, v);

            cost += edges[i].w;
            count++;
        }
    }

    if(count != n-1)
        printf("Graph is disconnected\n");
    else
        printf("Minimum Cost = %d\n", cost);

    return 0;
}