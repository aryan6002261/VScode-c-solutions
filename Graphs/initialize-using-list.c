#include <stdio.h>
#include <stdlib.h>

struct node {
    int vertex;
    struct node *next;
};

struct node *adj[20];

void addEdge(int u, int v) {
    struct node *p = malloc(sizeof(struct node));

    p->vertex = v;
    p->next = adj[u];
    adj[u] = p;

    p = malloc(sizeof(struct node));

    p->vertex = u;
    p->next = adj[v];
    adj[v] = p;
}

int main() {
    int n, e, u, v;

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    for(int i = 0; i < n; i++)
        adj[i] = NULL;

    printf("Enter edges:\n");

    for(int i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);
        addEdge(u, v);
    }

    printf("\nAdjacency List:\n");

    for(int i = 0; i < n; i++) {
        struct node *temp = adj[i];

        printf("%d -> ", i);

        while(temp != NULL) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }

        printf("NULL\n");
    }

    return 0;
}