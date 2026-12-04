// Experiment 7: 0/1 Knapsack — Greedy vs Dynamic Programming

#include<stdio.h>

#define MAX 20

struct Item
{
    int weight;
    int profit;
    float ratio;
};

int main()
{
    struct Item item[MAX], temp;
    int n, capacity;
    int totalWeight = 0;
    int totalProfit = 0;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item:\n");

    for(int i = 0; i < n; i++)
    {
        scanf("%d %d", &item[i].weight, &item[i].profit);

        item[i].ratio = (float)item[i].profit / item[i].weight;
    }

    printf("Enter Knapsack capacity: ");
    scanf("%d", &capacity);

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(item[i].ratio < item[j].ratio)
            {
                temp = item[i];
                item[i] = item[j];
                item[j] = temp;
            }

        }
    }

    printf("\nSelected items:\n");

    for(int i = 0; i < n; i++)
    {
        if(totalWeight + item[i].weight <= capacity)
        {
            totalWeight += item[i].weight;
            totalProfit += item[i].profit;

            printf("Weight = %d, Profit = %d\n", item[i].weight,item[i].profit);

        }
    }

    printf("\nTotal Weight = %d\n", totalWeight);
    printf("Maximum Profit using Greedy = %d\n", totalProfit);

    return 0;
}
