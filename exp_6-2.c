#include<stdio.h>

#define MAX 100
#define INF 99999

struct Edge
{
    int source;
    int destination;
    int weight;
};

int main()
{
    struct Edge edges[MAX];

    int dist[MAX];
    int V, E;
    int source;
    int i,j;

    printf("Enter the number of vertices:");
    scanf("%d", &V);

    printf("Enter the number of Edges:");
    scanf("%d", &E);

    printf("Enter source, destination and weight of each edge:\n");

    for(i = 0; i < E; i++)
    {
        scanf("%d %d %d",&edges[i].source,&edges[i].destination, &edges[i].weight);

    }

    printf("Enter source vertex:");
    scanf("%d", &source);

    for(i = 0; i < V; i++)
    {
        dist[i] = INF;
    }

    dist[source] = 0;

    for(i = 1; i <= V - 1; i++)
    {
        for(j = 0; j < E; j++)
        {
            int u = edges[j].source;
            int v = edges[j].destination;
            int w = edges[j].weight;

            if(dist[u] != INF && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
            }
        }

    }

    for(j = 0; j < E; j++)
    {
        int u = edges[j].source;
        int v = edges[j].destination;
        int w = edges[j].weight;

        if(dist[u] != INF && dist[u] + w < dist[v])
        {
            printf("\nNegative weight cycle detected.\n");
            return 0;
        }
    }

    printf("\nShortest distances using Bellman-Ford:\n");

    for(i = 0; i < V; i++)
    {
        if(dist[i] == INF)
        {
            printf("%d -> %d = INF\n", source, i);
        }
        else
        {
            printf("%d -> %d = %d\n", source,i,dist[i]);
        }
    }
    return 0;
}
