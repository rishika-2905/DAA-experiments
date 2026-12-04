// Experiment 11: 0/1 Knapsack — Branch and Bound

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int level;
    int value;
    int weight;
    double bound;
} Node;

Node queue[100];
int front = 0, rear = 0;

double bound(Node node, int n, int capacity, int weights[], int values[]) {
    if (node.weight >= capacity)
        return 0;

    double totalValue = node.value;
    int totalWeight = node.weight;
    int level = node.level + 1;

    while (level < n && totalWeight + weights[level] <= capacity) {
        totalWeight += weights[level];
        totalValue += values[level];
        level++;
    }

    if (level < n) {
        int remaining = capacity - totalWeight;
        totalValue += (double)values[level] * remaining / weights[level];
    }

    return totalValue;
}

void enqueue(Node node) {
    queue[rear++] = node;
}

Node dequeue() {
    return queue[front++];
}

int knapsackBranchBound(int weights[], int values[], int n, int capacity) {
    int maxValue = 0, i, j;

    // Sort items by value/weight ratio
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            double r1 = (double)values[j] / weights[j];
            double r2 = (double)values[j + 1] / weights[j + 1];

            if (r1 < r2) {
                int tempWeight = weights[j];
                weights[j] = weights[j + 1];
                weights[j + 1] = tempWeight;

                int tempValue = values[j];
                values[j] = values[j + 1];
                values[j + 1] = tempValue;
            }
        }
    }

    Node root;
    root.level = -1;
    root.value = 0;
    root.weight = 0;
    root.bound = bound(root, n, capacity, weights, values);

    enqueue(root);

    while (front < rear) {
        Node current = dequeue();

        if (current.level == n - 1)
            continue;

        int level = current.level + 1;

        // Include item
        int includedWeight = current.weight + weights[level];
        int includedValue = current.value + values[level];

        if (includedWeight <= capacity && includedValue > maxValue)
            maxValue = includedValue;

        Node included;
        included.level = level;
        included.value = includedValue;
        included.weight = includedWeight;
        included.bound = bound(included, n, capacity, weights, values);

        if (included.bound > maxValue)
            enqueue(included);

        // Exclude item
        Node excluded;
        excluded.level = level;
        excluded.value = current.value;
        excluded.weight = current.weight;
        excluded.bound = bound(excluded, n, capacity, weights, values);

        if (excluded.bound > maxValue)
            enqueue(excluded);
    }

    return maxValue;
}

int main() {
    int weights[] = {10, 20, 30};
    int values[] = {60, 100, 120};
    int capacity = 50;
    int n = 3;

    printf("Maximum value using Branch and Bound: %d\n",
           knapsackBranchBound(weights, values, n, capacity));

    return 0;
}