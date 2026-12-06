#include <stdio.h>

#define MAX 20

int main() {
    int a[MAX][MAX] = {0};
    int n, choice, u, v, w;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 = no edge):\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    }

    while(1) {

        printf("\n1.Add Edge");
        printf("\n2.Delete Edge");
        printf("\n3.Modify Edge Weight");
        printf("\n4.Display");
        printf("\n5.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter vertices (u v): ");
                scanf("%d%d", &u, &v);

                if(u < 0 || u >= n || v < 0 || v >= n) {
                    printf("Invalid vertices");
                    break;
                }

                printf("Enter edge weight: ");
                scanf("%d", &w);

                a[u][v] = w;
                a[v][u] = w;

                printf("Edge Added");
                break;

            case 2:
                printf("Enter edge to delete (u v): ");
                scanf("%d%d", &u, &v);

                if(u < 0 || u >= n || v < 0 || v >= n) {
                    printf("Invalid vertices");
                    break;
                }

                a[u][v] = 0;
                a[v][u] = 0;

                printf("Edge Deleted");
                break;

            case 3:
                printf("Enter edge to modify (u v): ");
                scanf("%d%d", &u, &v);

                if(u < 0 || u >= n || v < 0 || v >= n) {
                    printf("Invalid vertices");
                    break;
                }

                if(a[u][v] == 0) {
                    printf("Edge does not exist");
                    break;
                }

                printf("Enter new weight: ");
                scanf("%d", &w);

                a[u][v] = w;
                a[v][u] = w;

                printf("Edge Modified");
                break;

            case 4:
                printf("\nAdjacency Matrix:\n");

                for(int i = 0; i < n; i++) {
                    for(int j = 0; j < n; j++)
                        printf("%d ", a[i][j]);

                    printf("\n");
                }

                break;

            case 5:
                return 0;

            default:
                printf("Invalid Choice");
        }
    }
}