#include <stdio.h>

#define MAX 20

int main() {
    int a[MAX][MAX] = {0};
    int vertex[MAX];
    int n, choice, v, x;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter vertex labels:\n");

    for(int i = 0; i < n; i++)
        scanf("%d", &vertex[i]);

    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    }

    while(1) {

        printf("\n1.Add Vertex");
        printf("\n2.Delete Vertex");
        printf("\n3.Modify Vertex");
        printf("\n4.Display");
        printf("\n5.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                if(n == MAX) {
                    printf("Maximum capacity reached");
                    break;
                }

                printf("Enter new vertex label: ");
                scanf("%d", &x);

                vertex[n] = x;

                for(int i = 0; i <= n; i++) {
                    a[n][i] = 0;
                    a[i][n] = 0;
                }

                n++;

                printf("Vertex Added");
                break;

            case 2:
                printf("Enter vertex index to delete: ");
                scanf("%d", &v);

                if(v < 0 || v >= n) {
                    printf("Invalid vertex");
                    break;
                }

                // Delete row
                for(int i = v; i < n-1; i++) {
                    vertex[i] = vertex[i+1];

                    for(int j = 0; j < n; j++)
                        a[i][j] = a[i+1][j];
                }

                // Delete column
                for(int j = v; j < n-1; j++) {
                    for(int i = 0; i < n-1; i++)
                        a[i][j] = a[i][j+1];
                }

                n--;

                printf("Vertex Deleted");
                break;

            case 3:
                printf("Enter vertex index to modify: ");
                scanf("%d", &v);

                if(v < 0 || v >= n) {
                    printf("Invalid vertex");
                    break;
                }

                printf("Enter new label: ");
                scanf("%d", &x);

                vertex[v] = x;

                printf("Vertex Modified");
                break;

            case 4:
                printf("\nVertices: ");

                for(int i = 0; i < n; i++)
                    printf("%d ", vertex[i]);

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