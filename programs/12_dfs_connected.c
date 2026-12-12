#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];

void dfs(int v, int n) {
    visited[v] = 1;
    printf("%d ", v);

    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(i, n);
        }
    }
}

int is_connected(int n) {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    printf("DFS traversal starting from vertex 0: ");
    dfs(0, n);
    printf("\n");

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int n;

    printf("Enter number of vertices (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter the %dx%d adjacency matrix:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &adj[i][j]) != 1) {
                printf("Invalid matrix entry.\n");
                return 1;
            }
        }
    }

    if (is_connected(n)) {
        printf("The graph is connected.\n");
    } else {
        printf("The graph is NOT connected.\n");
    }

    return 0;
}
