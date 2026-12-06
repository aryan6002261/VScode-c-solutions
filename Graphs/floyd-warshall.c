#include <stdio.h>

#define INF 99999

int main() {
    int n;
    int a[20][20];

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 = no edge):\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);

            if(i != j && a[i][j] == 0)
                a[i][j] = INF;
        }
    }

    // Floyd-Warshall
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {

                if(a[i][k] != INF &&
                   a[k][j] != INF &&
                   a[i][k] + a[k][j] < a[i][j]) {

                    a[i][j] = a[i][k] + a[k][j];
                }
            }
        }
    }

    printf("\nShortest Distance Matrix:\n");

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(a[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", a[i][j]);
        }

        printf("\n");
    }

    return 0;
}