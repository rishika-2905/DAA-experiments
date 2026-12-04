#include<stdio.h>

#define MAX 100

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int n , capacity;
    int weight[MAX];
    int profit[MAX];
    int dp[MAX][MAX];

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each items:\n");

    for(int i = 1; i <= n; i++)
    {
        scanf("%d %d", &weight[i], &profit[i]);
    }

    printf("Enter Knapsack capacity: ");
    scanf("%d", &capacity);

    for(int i = 0; i <= n; i++)
    {
        for(int w = 0; w <= capacity; w++)
        {
            if(i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }
            else if(weight[i] <= w)
            {
                dp[i][w] = max(dp[i - 1][w],
                               profit[i] + dp[i - 1][w - weight[i]]);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    printf("\nMaximum Profit using DP = %d\n", dp[n][capacity]);

    int w = capacity;

    printf("Selected items: \n");

    for(int i = n; i > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            printf("Item %d: Weight = %d, profit = %d\n", i,weight[i], profit[i]);

            w = w - weight[i];
        }
    }

    return 0;
}
