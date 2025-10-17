#include <stdio.h>
#include <math.h>

#define NMAX 1002
#define INF 1000000007
#define MOD 1000000007

int dp[NMAX][NMAX];

int min(int a, int b) {
    if (a<b) {
        return a;
    }
    return b;
}

int main() {
    FILE *fin, *fout;
    fin = fopen("turcane.in", "r");
    fout = fopen("turcane.out", "w");
    
    int cer, n, m, l, c, ll, cc, p, q, r, i;
    
    scanf("%d%d%d%d%d%d", &cer, &n, &m, &p, &q, &r);
    
    if (cer==1) {
        for (l=1; l<=n; l++) {
            for (c=1; c<=m; c++) {
                dp[l][c] = INF;
            }
        }
        
        dp[1][1] = 0;
        
        for (l=1; l<=n; l++) {
            for (c=1; c<=m; c++) {
                for (cc=c+1; cc<=c+p && cc<=m; cc++) {
                    dp[l][cc] = min(dp[l][cc], dp[l][c]+1);
                }
                for (ll=l+1; ll<=l+q && ll<=n; ll++) {
                    dp[ll][c] = min(dp[ll][c], dp[l][c]+1);
                }
                for (i=1; i<=r; i++) {
                    ll = l+i;
                    cc = c+i;
                    if (ll<=n && cc<=m) {
                        dp[ll][cc] = min(dp[ll][cc], dp[l][c]+1);
                    }
                }
                ll = l+2;
                cc = c+1;
                if (ll<=n && cc<=m) {
                    dp[ll][cc] = min(dp[ll][cc], dp[l][c]+1);
                }
                ll = l+1;
                cc = c+2;
                if (ll<=n && cc<=m) {
                    dp[ll][cc] = min(dp[ll][cc], dp[l][c]+1);
                }
            }
        }
        printf("%d", dp[n][m]);
    } else {
        dp[1][1] = 1;
        for (l=1; l<=n; l++) {
            for (c=1; c<=m; c++) {
                dp[l][c]%=MOD;
                for (cc=c+1; cc<=c+p && cc<=m; cc++) {
                    dp[l][cc] += dp[l][c];
                    dp[l][cc] %= MOD;
                }
                for (ll=l+1; ll<=l+q && ll<=n; ll++) {
                    dp[ll][c] += dp[l][c];
                    dp[ll][c] %= MOD;
                }
                for (i=1; i<=r; i++) {
                    ll = l+i;
                    cc = c+i;
                    if (ll<=n && cc<=m) {
                        dp[ll][cc] += dp[l][c];
                        dp[ll][cc] %= MOD;
                    }
                }
                ll = l+2;
                cc = c+1;
                if (ll<=n && cc<=m) {
                    dp[ll][cc] += dp[l][c];
                    dp[ll][cc] %= MOD;
                }
                ll = l+1;
                cc = c+2;
                if (ll<=n && cc<=m) {
                    dp[ll][cc] += dp[l][c];
                    dp[ll][cc] %= MOD;
                }
            }
        }
        
        /*
        for (l=1; l<=n; l++) {
            for (c=1; c<=m; c++) {
                printf("%d ", dp[l][c]);
            }
            printf("\n");
        }
        */
        
        printf("%d", dp[n][m]);
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
