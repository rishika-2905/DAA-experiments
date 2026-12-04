// Experiment 10: 0/1 Knapsack — Backtracking

#include <stdio.h>

int bestValue = 0;

void knapsackBacktracking(int weights[], int values[], int n, int capacity, int index, int currentWeight, int currentValue) {
    if (currentWeight > capacity)
        return;

    if (currentValue > bestValue)
        bestValue = currentValue;

    if (index == n)
        return;

    // Include current item
    knapsackBacktracking(weights, values, n, capacity, index + 1,
                         currentWeight + weights[index],
                         currentValue + values[index]);

    // Exclude current item
    knapsackBacktracking(weights, values, n, capacity, index + 1,
                         currentWeight, currentValue);
}

int main() {
    int weights[] = {10, 20, 30};
    int values[] = {60, 100, 120};
    int capacity = 50;
    int n = 3;

    knapsackBacktracking(weights, values, n, capacity, 0, 0, 0);

    printf("Maximum value using Backtracking: %d\n", bestValue);
    return 0;
}