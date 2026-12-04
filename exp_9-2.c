#include<stdio.h>

#define MAX 20

typedef struct
{
    int weight;
    int profit;
    int ratio;
}Item;

Item item[MAX];
int n, capacity;
int maxProfit = 0;

void sortItems()
{
    Item temp;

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
}

float bound(int index, int currentWeight, int currentProfit)
{
    if(currentWeight >= capacity)
    {
        return currentProfit;
    }

    float result = currentProfit;
    int totalWeight = currentWeight;

    for(int i = index; i < n; i++)
    {
        if(totalWeight + item[i].weight <= capacity)
        {
            totalWeight += item[i].weight;
            result += item[i].profit;
        }
        else
        {
            int remaining = capacity - totalWeight;
            result += remaining * item[i].ratio;
            break;
        }
    }

    return result;
}

void branchAndBound(int index, int currentWeight, int currentProfit)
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

    if(bound(index, currentWeight, currentProfit) <= maxProfit)
    {
        return;
    }

    branchAndBound(index + 1, currentWeight + item[index].weight, currentProfit + item[index].profit);
    branchAndBound(index + 1, currentWeight, currentProfit);
}

int main()
{
    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item :\n");

    for(int i = 0; i < n; i++)
    {
        scanf("%d %d", &item[i].weight, &item[i].profit);
        item[i].ratio =(float)item[i].profit / item[i].weight;
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    sortItems();
    branchAndBound(0,0,0);

    printf("\nMaximum Profit using Branch and Bound = %d\n", maxProfit);

    return 0;
}
