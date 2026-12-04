
#include <stdio.h>
#define V 5
#define E 8
#define INF 9999


struct Edge {
    int src, dest, weight;
};

void bellmanFord(struct Edge edges[], int source) {
    int dist[V];
    int i, j;

    for(i = 0; i < V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for(i = 1; i < V; i++) {
        for(j = 0; j < E; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;

            if(dist[u] != INF &&
               dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    printf("\nBellman Ford Result:\n");

    for(i = 0; i < V; i++)
        printf("Vertex %d : %d\n", i, dist[i]);

    for(j = 0; j < E; j++) {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;

        if(dist[u] != INF &&
           dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected!\n");
            return;
        }
    }
}

void dijkstra(int graph[V][V], int source) {
    int dist[V], visited[V] = {0};
    int i, j, min, u;

    for(i = 0; i < V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for(i = 0; i < V - 1; i++) {
        min = INF;
        u = -1;

        for(j = 0; j < V; j++) {
            if(!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(j = 0; j < V; j++) {
            if(!visited[j] && graph[u][j] != 0 &&
               dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    printf("\nDijkstra Result:\n");

    for(i = 0; i < V; i++)
        printf("Vertex %d : %d\n", i, dist[i]);
}

int main() {
    struct Edge edges[E] = {
        {0, 1, 6},
        {0, 2, 7},
        {1, 2, 8},
        {1, 3, 5},
        {1, 4, -4},
        {2, 3, -3},
        {2, 4, 9},
        {3, 4, 7}
    };

    int graph[V][V] = {
        {0, 6, 7, 0, 0},
        {0, 0, 8, 5, 0},
        {0, 0, 0, 0, 9},
        {0, 0, 0, 0, 7},
        {0, 0, 0, 0, 0}
    };

    clock_t start, end;

    start = clock();
    bellmanFord(edges, 0);
    end = clock();

    printf("Bellman Ford Time: %f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    dijkstra(graph, 0);
    end = clock();

    printf("Dijkstra Time: %f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}
