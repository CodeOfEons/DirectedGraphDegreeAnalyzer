#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j;
    int **adj;       // adjacency matrix (dynamic allocation for large n)
    int *in_deg, *out_deg;
    clock_t start, end;
    double time_taken;

    printf("Enter number of vertices:");
    scanf("%d", &n);

    // Allocating adjacency matrix dynamically
    adj = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++) {
        adj[i] = (int *)malloc(n * sizeof(int));
    }

    // Allocating degree arrays dynamically
    in_deg = (int *)calloc(n, sizeof(int));
    out_deg = (int *)calloc(n, sizeof(int));

    srand(time(NULL));

    // Generating random directed graph
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j)
                adj[i][j] = 0;  
            else
                adj[i][j] = rand() % 2;
        }
    }

    // Prints adjacency matrix only if n <= 100
    if  (n <= 100){
        printf("\nAdjacency Matrix:\n");
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                printf("%d ", adj[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("\nAdjacency Matrix is too large to display (n > 100).\n");
    }

    start = clock();

    // Counts in-degree & out-degree
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (adj[i][j] == 1) {
                out_deg[i]++;
                in_deg[j]++;
            }
        }
    }

    long long sum_in = 0, sum_out = 0;
    for (i = 0; i < n; i++) {
        sum_in += in_deg[i];
        sum_out += out_deg[i];
    }

    end = clock();
    time_taken = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;

    printf("\nNumber of vertices: %d\n", n);
    printf("Sum of In-Degrees = %lld\n", sum_in);
    printf("Sum of Out-Degrees = %lld\n", sum_out);

    if (sum_in == sum_out)
        printf("Sum of In-Degrees and Out-Degrees are equal.\n");

    printf("Computational time = %.2f ms\n", time_taken);

    
    for (i = 0; i < n; i++) {
        free(adj[i]);
    }
    free(adj);
    free(in_deg);
    free(out_deg);

    return 0;
}
