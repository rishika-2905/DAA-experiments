#include <stdio.h>
int main()
{
    int n, i;
    int start[20], finish[20];
    int lastFinish;
    printf("Enter number of activities: ");
    scanf("%d", &n);
    printf("Enter start and finish time:\n");
    for(i=0; i<n; i++)
    {
        scanf("%d %d", &start[i], &finish[i]);
    }
    printf("Selected activities: ");
    printf("A1 ");
    lastFinish=finish[0];
    for(i=1; i<n; i++)
    {
        if(start[i]>=lastFinish)
        {
            printf("A%d ",i+1);
            lastFinish=finish[i];
        }
    }
    return 0;
}