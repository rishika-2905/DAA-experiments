// Experiment 13: Naive, Rabin-Karp, and KMP String Matching


#include <stdio.h>
#include <string.h>
#include <time.h>

void naiveSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int i, j;

    printf("Naive Search positions: ");

    for (i = 0; i <= n - m; i++) {
        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }

        if (j == m)
            printf("%d ", i);
    }

    printf("\n");
}

void rabinKarpSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int i, j;

    int prime = 101;
    int base = 256;

    int patternHash = 0, textHash = 0, h = 1;

    for (i = 0; i < m - 1; i++)
        h = (h * base) % prime;

    for (i = 0; i < m; i++) {
        patternHash = (patternHash * base + pattern[i]) % prime;
        textHash = (textHash * base + text[i]) % prime;
    }

    printf("Rabin-Karp positions: ");

    for (i = 0; i <= n - m; i++) {
        if (patternHash == textHash) {
            for (j = 0; j < m; j++) {
                if (text[i + j] != pattern[j])
                    break;
            }

            if (j == m)
                printf("%d ", i);
        }

        if (i < n - m) {
            textHash = (base * (textHash - text[i] * h) + text[i + m]) % prime;

            if (textHash < 0)
                textHash += prime;
        }
    }

    printf("\n");
}

void computeLPS(char pattern[], int lps[]) {
    int m = strlen(pattern);
    int length = 0, i = 1;

    lps[0] = 0;

    while (i < m) {
        if (pattern[i] == pattern[length]) {
            length++;
            lps[i] = length;
            i++;
        } else {
            if (length != 0)
                length = lps[length - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void kmpSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);

    int lps[100];
    computeLPS(pattern, lps);

    int i = 0, j = 0;

    printf("KMP positions: ");

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;

            if (j == m) {
                printf("%d ", i - j);
                j = lps[j - 1];
            }
        } else {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    printf("\n");
}

int main() {
    char text[] = "ABABDABACDABABCABAB";
    char pattern[] = "ABABCABAB";

    clock_t start, end;
    double naiveTime, rabinTime, kmpTime;

    start = clock();
    naiveSearch(text, pattern);
    end = clock();
    naiveTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    rabinKarpSearch(text, pattern);
    end = clock();
    rabinTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    kmpSearch(text, pattern);
    end = clock();
    kmpTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Naive time: %lf seconds\n", naiveTime);
    printf("Rabin-Karp time: %lf seconds\n", rabinTime);
    printf("KMP time: %lf seconds\n", kmpTime);

    return 0;
}