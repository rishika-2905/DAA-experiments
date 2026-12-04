// Experiment 8: Sum of Subset — Backtracking

#include<stdio.h>

#define MAX 20

int set[MAX];
int subset[MAX];
int n, target;
int found = 0;

void sumofsubset(int index, int currentSum, int subsetSize)
{
    if(currentSum == target)
    {
        found = 1;
        printf("{");

        for(int i = 0; i < subsetSize; i++)
        {
            printf("%d", subset[i]);
        }

        printf("}\n");
        return;
    }

    if(index == n)
    {
        return;
    }
    if(currentSum > target)
    {
        return;
    }

    subset[subsetSize] = set[index];

    sumofsubset(index + 1, currentSum + set[index], subsetSize + 1);
    sumofsubset(index + 1, currentSum, subsetSize);
}

int main()
{
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements: \n");

    for(int i = 0; i < n; i++)
    {
        scanf("%d", &set[i]);
    }

    printf("Enter the target sum: ");
    scanf("%d", &target);

    printf("\nSubsets with sum %d are: \n", target);
    sumofsubset(0,0,0);

    if(!found)
    {
        printf("No subset found.\n");
    }
    return 0;
}
