#include<stdio.h>
#include<limits.h>

#define MAX 21

int m[MAX][MAX];
int s[MAX][MAX];

void printOrder(int i, int j)
{
    if(i == j)
    {
        printf("A%d", i);
        return;
    }

    printf("(");

    printOrder(i, s[i][j]);
    printf(" x ");
    printOrder(s[i][j] + 1, j);

    printf(")");
}

int main()
{
    int n;
    int p[MAX];
    int i, j, k, len;
    int cost;

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    if(n < 1 || n >= MAX)
    {
        printf("Invalid number of matrices.\n");
        return 1;
    }

    printf("Enter %d dimensions:\n", n + 1);

    for(i = 0; i <= n; i++)
    {
        scanf("%d", &p[i]);
    }

    for(i = 1; i <= n; i++)
    {
        m[i][i] = 0;
    }

    for(len = 2; len <= n; len++)
    {
        for(i = 1; i <= n - len + 1; i++)
        {
            j = i + len - 1;
            m[i][j] = INT_MAX;

            for(k = i; k < j; k++)
            {
                cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];

                if(cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nMinimum number of Multiplications = %d\n", m[1][n]);
    printf("Optimal Parenthesization = ");
    printOrder(1, n);

    printf("\n");

    return 0;
}
