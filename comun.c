#include <stdio.h>

#define NMAX 100
#define INF 2147483647

int v[NMAX];
int w[NMAX];

int dp[NMAX][NMAX];
int lung[NMAX][NMAX];

int modul(int a, int b) {
    if (a>b) {
        return a-b;
    }
    return b-a;
}

int min(int a, int b) {
    if (a<b) {
        return a;
    }
    return b;
}

int main() {
    FILE *fin, *fout;
    fin = fopen("comun.in", "r");
    fout = fopen("comun.out", "w");
    
    int n, m, i, j, ok, val;
    
    fscanf(fin, "%d%d", &n, &m);
    
    for (i=1; i<=n; i++) {
        fscanf(fin, "%d", &v[i]);
    }
    for (i=1; i<=m; i++) {
        fscanf(fin, "%d", &w[i]);
    }
    
    ok = 0;
    for (j=1; j<=m; j++) {
        if (v[1]==w[j]) {
            ok = 1;
            lung[1][j] = 1;
            val = v[1]*modul(j, 1);
            dp[1][j] = val;
        }
        if (ok==1) {
            lung[1][j] = 1;
            dp[1][j] = val;
        }
        if (ok==0) {
            dp[1][j] = INF;
        }
    }
    
    ok = 0;
    for (i=1; i<=n; i++) {
        if (w[1]==v[i]) {
            ok = 1;
            lung[i][1] = 1;
            val = w[1]*modul(i, 1);
            dp[i][1] = val;
        }
        if (ok==1) {
            lung[i][1] = 1;
            dp[i][1] = val;
        }
        if (ok==0) {
            dp[i][1] = INF;
        }
    }
    
    for (i=2; i<=n; i++) {
        for (j=2; j<=m; j++) {
            if (v[i]==w[j]) {
                lung[i][j] = lung[i-1][j-1]+1;
                
                if (lung[i][j]==1) {
                    dp[i][j] = v[i]*modul(i, j);
                } else {
                    dp[i][j] = dp[i-1][j-1] + v[i]*modul(i, j);
                }

                if (lung[i-1][j]==lung[i][j]) {
                    dp[i][j] = min(dp[i][j], dp[i-1][j]);
                }
                if (lung[i][j-1]==lung[i][j]) {
                    dp[i][j] = min(dp[i][j], dp[i][j-1]);
                }
            } else {
                if (lung[i][j-1]==lung[i-1][j]) {
                    dp[i][j] = min(dp[i-1][j], dp[i][j-1]);
                    lung[i][j] = lung[i][j-1];
                } else if (lung[i-1][j]>lung[i][j-1]) {
                    lung[i][j] = lung[i-1][j];
                    dp[i][j] = dp[i-1][j];
                } else {
                    lung[i][j] = lung[i][j-1];
                    dp[i][j] = dp[i][j-1];
                }
            }
        }
    }
    
    fprintf(fout, "%d\n", dp[n][m]);
    
    fclose(fin);
    fclose(fout);
    return 0;
}
