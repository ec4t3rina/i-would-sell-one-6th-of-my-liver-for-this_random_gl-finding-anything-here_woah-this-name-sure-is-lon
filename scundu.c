#include <stdio.h>
#include <math.h>

#define NMAX 1000002
#define MOD 1000000007

int dp[2][NMAX];

int main() {
    int n, i, j;
    
    scanf("%d", &n);
    
    for (i=0; i<=n; i++) {
        dp[0][i] = 1;
    }
    for (i=1; i<=n; i++) {
        for (j=i; j<=n; j++) {
            dp[1][j] = (dp[0][j]+dp[1][j-1])%MOD;
        }
        for (j=0; j<=n; j++) {
            dp[0][j] = dp[1][j];
            dp[1][j] = 0;
        }
    }

    printf("%d\n", dp[0][n]);
    
    
    return 0;
}
