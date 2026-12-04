#include <stdio.h>

void sortActivities(int id[], int start[], int finish[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (finish[j] > finish[j + 1]) {
                int temp = finish[j];
                finish[j] = finish[j + 1];
                finish[j + 1] = temp;

                temp = start[j];
                start[j] = start[j + 1];
                start[j + 1] = temp;

                temp = id[j];
                id[j] = id[j + 1];
                id[j + 1] = temp;
            }
        }
    }
}

void activitySelection(int id[], int start[], int finish[], int n) {
    int i, j;

    printf("Selected Activities: ");
    
    i = 0;
    printf("A%d ", id[i]);

    for (j = 1; j < n; j++) {
        if (start[j] >= finish[i]) {
            printf("A%d ", id[j]);
            i = j;
        }
    }
    printf("\n");
}

int main() {
    int id[] = {1, 2, 3, 4, 5};
    int start[] = {1, 5, 12, 3, 8};
    int finish[] = {10, 13, 23, 7, 2};
    int n = sizeof(start) / sizeof(start[0]);

    printf("Activities with start and finish times:\n");
    for (int i = 0; i < n; i++) {
        printf("A%d: Start=%d, Finish=%d\n", id[i], start[i], finish[i]);
    }
    printf("\n");

    sortActivities(id, start, finish, n);
    activitySelection(id, start, finish, n);

    return 0;
}

