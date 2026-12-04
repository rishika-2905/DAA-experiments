
#include <stdio.h>
#include <string.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    char X[100], Y[100];
    int dp[100][100];
    int m, n, i, j;

    printf("Enter first string: ");
    scanf("%99s", X);

    printf("Enter second string: ");
    scanf("%99s", Y);

    m = strlen(X);
    n = strlen(Y);

    // Initialize first row and column
    for(i = 0; i <= m; i++)
        dp[i][0] = 0;

    for(j = 0; j <= n; j++)
        dp[0][j] = 0;

    // Build DP table
    for(i = 1; i <= m; i++)
    {
        for(j = 1; j <= n; j++)
        {
            if(X[i-1] == Y[j-1])
            {
                dp[i][j] = 1 + dp[i-1][j-1];
            }
            else
            {
                dp[i][j] = max(dp[i-1][j],
                               dp[i][j-1]);
            }
        }
    }

    printf("Length of LCS = %d", dp[m][n]);

    return 0;
}
