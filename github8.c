/*
Aim: To write a C program that accepts an undirected weighted graph and a starting node,
     computes the shortest paths to all other nodes using Dijkstra's algorithm.
     Unreachable nodes will have distance -1.
*/

#include <stdio.h>
#include <limits.h>

#define MAX 100

int n, edges[MAX][MAX];

int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, min_index = -1;
    for (int i = 1; i <= n; i++) {
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            min_index = i;
        }
    }
    return min_index;
}

void dijkstra(int start) {
    int dist[MAX], visited[MAX] = {0};

    for (int i = 1; i <= n; i++)
        dist[i] = INT_MAX;

    dist[start] = 0;

    for (int count = 1; count <= n; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;

        visited[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (!visited[v] && edges[u][v] > 0 && dist[u] != INT_MAX
                && dist[u] + edges[u][v] < dist[v]) {
                dist[v] = dist[u] + edges[u][v];
            }
        }
    }

    printf("\nShortest distances from node %d:\n", start);
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INT_MAX)
            printf("%d : -1\n", i);
        else
            printf("%d : %d\n", i, dist[i]);
    }
}

int main() {
    int m, u, v, w, start;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            edges[i][j] = 0;

    printf("Enter edges (node1 node2 weight):\n");
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &u, &v, &w);
        edges[u][v] = w;
        edges[v][u] = w;
    }

    printf("Enter starting node: ");
    scanf("%d", &start);

    dijkstra(start);

    return 0;
}

/*
Sample Input:
Enter number of nodes: 6
Enter number of edges: 8
Enter edges (node1 node2 weight):
1 2 7
1 3 9
1 6 14
2 3 10
2 4 15
3 4 11
3 6 2
4 5 6
Enter starting node: 1

Output:
Shortest distances from node 1:
1 : 0
2 : 7
3 : 9
4 : 20
5 : 26
6 : 11
*/