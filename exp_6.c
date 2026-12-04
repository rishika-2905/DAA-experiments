// Experiment 6: Dijkstra vs Bellman-Ford
#include<stdio.h>
#define MAX 20
#define INF 99999

int main()
{
    int graph[MAX][MAX];
    int dist[MAX];
    int visited[MAX] = {0};

    int n, source;
    int i, j, count, u, min;

    printf("Enter number of Vertices: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("Invalid number of vertices (must be 1 to %d).\n", MAX);
        return 1;
    }

    printf("Enter Adjacency matrix:\n");
    printf("(Enter 0 if there is no edge)\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source Vertex (0 to %d): ", n - 1);
    scanf("%d", &source);

    if(source < 0 || source >= n)
    {
        printf("Invalid source vertex.\n");
        return 1;
    }

    for(i = 0; i < n; i++)
    {
        dist[i] = INF;
    }

    dist[source] = 0;

    for(count = 0; count < n - 1; count++)
    {
        min = INF;
        u = -1;
        for(i = 0; i < n; i++)
        {
            if(!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
        {
            break;
        }

        visited[u] = 1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] && graph[u][j] != 0
                && dist[u] != INF &&
                dist[u] + graph[u][j] < dist[j])
            {
                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    printf("Shortest distances using Dijkstra:\n");

    for(i = 0; i < n; i++)
    {
        if(dist[i] == INF)
        {
            printf("%d -> %d = INF\n", source, i);
        }
        else
        {
            printf("%d -> %d = %d\n", source, i, dist[i]);
        }
    }

    return 0;
}

