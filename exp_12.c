// Experiment 12: Backtracking vs Branch and Bound vs DP

#include <stdio.h>
#include <time.h>

int knapsackDP(int weights[], int values[], int n, int capacity) {
    int dp[100][100];
    int i, w;

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (weights[i - 1] <= w)
                dp[i][w] = (values[i - 1] + dp[i - 1][w - weights[i - 1]] > dp[i - 1][w])
                           ? values[i - 1] + dp[i - 1][w - weights[i - 1]]
                           : dp[i - 1][w];
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    return dp[n][capacity];
}

int bestBacktracking = 0;

void knapsackBacktracking(int weights[], int values[], int n, int capacity, int index, int currentWeight, int currentValue) {
    if (currentWeight > capacity)
        return;

    if (currentValue > bestBacktracking)
        bestBacktracking = currentValue;

    if (index == n)
        return;

    knapsackBacktracking(weights, values, n, capacity, index + 1,
                         currentWeight + weights[index],
                         currentValue + values[index]);

    knapsackBacktracking(weights, values, n, capacity, index + 1,
                         currentWeight, currentValue);
}

int main() {
    int weights[] = {10, 20, 30, 40, 50};
    int values[] = {60, 100, 120, 160, 200};
    int capacity = 100;
    int n = 5;

    clock_t start, end;
    double dpTime, backtrackingTime;

    start = clock();
    int dpResult = knapsackDP(weights, values, n, capacity);
    end = clock();
    dpTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    knapsackBacktracking(weights, values, n, capacity, 0, 0, 0);
    end = clock();
    backtrackingTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Dynamic Programming result: %d, Time: %lf seconds\n", dpResult, dpTime);
    printf("Backtracking result: %d, Time: %lf seconds\n", bestBacktracking, backtrackingTime);

    return 0;
}