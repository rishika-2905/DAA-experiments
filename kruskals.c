#include <stdio.h>

int main()
{
    int n, e;
    int u[20], v[20], w[20];
    int parent[20];
    int i, j, temp;
    int count=0, cost=0;
    printf("Enter number of vertices:");
    scanf("%d", &n);
    printf("Enter number of edges:");
    scanf("%d", &e);
    printf("Enter edges (u v weight):\n");
    for(i=0; i<e; i++)
    {
        scanf("%d %d %d", &u[i], &v[i], &w[i]);
    }
    for(i=0; i<n;i++)
    {
        parent[i] = i;
    }
    // Sort edges according to weight
    for(i=0; i<e-1; i++)
    {
        for(j=0; j<e-i-1; j++)
        {
            if(w[j]>w[j + 1])
            {
                temp = w[j];
                w[j] = w[j + 1];
                w[j + 1] = temp;
                temp = u[j];
                u[j] = u[j + 1];
                u[j + 1] = temp;
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
    printf("\nEdges in MST:\n");
    for(i=0; i<e; i++)
    {
        int a=u[i];
        int b=v[i];
        while(parent[a]!=a)
            a=parent[a];
        while(parent[b]!=b)
            b=parent[b];
        if(a!=b)
        {
            printf("%d-%d=%d\n",u[i],v[i],w[i]);
            cost=cost+w[i];
            parent[a]=b;
            count++;
        }
        if(count==n-1)
            break;
    }
    printf("Minimum cost=%d\n", cost);
    return 0;
}