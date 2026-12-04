// Experiment 4: Activity Selection — Greedy Approach
#include <stdio.h>

int activitySelection(int start[], int finish[], int n) {
    int i, j;
    i = 0;
    printf("A%d ", i + 1);

    for (j = 1; j < n; j++) {
        if (start[j] >= finish[i]) {
            printf("A%d ", j + 1);
            i = j;
        }
    }
    return 0;
}

int main() {
    int start[] = {1, 5, 12, 3, 8};
    int finish[] = {10, 13, 23, 7, 2};
    int n = sizeof(start) / sizeof(start[0]);

    printf("Activities with start and finish times :\n");
    for (int i = 0; i < n; i++) {
        printf("A%d: Start=%d, Finish=%d\n", i + 1, start[i], finish[i]);
    }
    printf("\n");
    activitySelection(start, finish, n);
    return 0;
}
