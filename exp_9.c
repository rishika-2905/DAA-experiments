// Experiment 9: N-Queens — Backtracking

#include<stdio.h>

#define MAX 20

int weight[MAX], profit[MAX];
int n, capacity;
int maxProfit = 0;

void knapsack(int index, int currentWeight, int currentProfit)
{
    if(currentWeight > capacity)
    {
        return;
    }

    if(currentProfit > maxProfit)
    {
        maxProfit = currentProfit;
    }

    if(index == n)
    {
        return;
    }

    knapsack(index + 1, currentWeight + weight[index], currentProfit + profit[index]);
    knapsack(index + 1, currentWeight , currentProfit);
}

int main()
{
    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit od each items:\n");

    for(int i = 0; i < n; i++)
    {
        scanf("%d %d", &weight[i], &profit[i]);
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    knapsack(0,0,0);

    printf("\nMaximum Profit using Backtracking = %d\n", maxProfit);

    return 0;
}
