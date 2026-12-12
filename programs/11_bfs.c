#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int queue[MAX];
int front = -1;
int rear = -1;

void enqueue(int v) {
    if (rear == MAX - 1) {
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = v;
}

int dequeue(void) {
    if (front == -1 || front > rear) {
        return -1;
    }
    return queue[front++];
}

int is_queue_empty(void) {
    return front == -1 || front > rear;
}

void bfs(int n, int start) {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    front = -1;
    rear = -1;

    visited[start] = 1;
    enqueue(start);

    printf("BFS traversal starting from vertex %d: ", start);
    while (!is_queue_empty()) {
        int curr = dequeue();
        printf("%d ", curr);

        for (int i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

int main(void) {
    int n, start;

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

    printf("Enter starting vertex (0 to %d): ", n - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    bfs(n, start);
    return 0;
}
