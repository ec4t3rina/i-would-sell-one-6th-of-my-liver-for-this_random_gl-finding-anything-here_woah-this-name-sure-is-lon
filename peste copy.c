#include <stdio.h>
#define NMAX 30
#define TMAX 200

int f[NMAX+1], d[NMAX+1], t[NMAX+1];
int dp[NMAX+1][TMAX];
int from[NMAX+1][TMAX][3];
int rez[NMAX+1];

int getmany( int lac, int timp ) {
    int nrp = f[lac] * timp - d[lac] * timp * ( timp - 1 ) / 2;
    return nrp;
}

int max(int a, int b) {
    if (a>b) {
        return a;
    }
    return b;
}

int main() {
    FILE *fin, *fout;
    fin = fopen("peste.in", "r");
    fout = fopen("peste.out", "w");
    
    int n, time, i, tt, lac, l, timp;
    
    fscanf(fin, "%d", &n);
    while( n ) {
        fscanf(fin, "%d", &time);
        time *= 12;
        for( i = 1; i <= n; i++ )
            fscanf(fin, "%d", &f[i]);
        for( i = 1; i <= n; i++ )
            fscanf(fin, "%d", &d[i]);
        for( i = 2; i <= n; i++ ) {
            fscanf(fin, "%d", &t[i]);
            t[i] += t[i-1];
        }
        
        for( i = 1; i <= n; i++ ) {
            int nrp = f[i];
            int timp = 1 + t[i];
            while( timp <= time ) {
                dp[i][timp] = dp[i][timp-1] + nrp;
                from[i][timp][2] = timp;
                nrp = max( 0, nrp - d[i] );
                timp++;
            }
        }
        
        
        for(lac = 2; lac <= n; lac++ ) {
            for(l = 1; l < lac; l++ ) {
                
                int travel = t[lac] - t[l];
                
                for(timp = travel + 1; timp <= time; timp++ ) {
                    for( tt = 1; tt + travel <= timp; tt++ ) {
                        
                        int ttt = tt;
                        if( d[lac] * ( tt - 1 ) > f[lac] )
                            ttt = f[lac] / d[lac];
                        
                        int newval = dp[l][timp-travel-tt] + getmany( lac, ttt );
                        
                        if( dp[lac][timp] < newval ) {
                            dp[lac][timp] = newval;
                            from[lac][timp][0] = l;
                            from[lac][timp][1] = timp - travel - tt;
                            from[lac][timp][2] = tt;
                        }
                        
                    }
                }
                
            }
        }
        
        
        
        int maxi = -1, where = 0, tt = 0;
        for( lac = 1; lac <= n; lac++ ) {
            for( timp = time; timp >= 1; timp-- ) {
                if( maxi < dp[lac][timp] ) {
                    maxi = dp[lac][timp];
                    where = lac;
                    tt = timp;
                }
            }
        }
        
        fprintf(fout, "%d\n", maxi);
        
        while( where > 0 ) {
            int auxw = where, auxt = tt;
            where = from[auxw][auxt][0];
            tt = from[auxw][auxt][1];
            
            rez[auxw] = from[auxw][auxt][2];
        }
        
        for( lac = 1; lac <= n; lac++ ) {
            fprintf(fout, "%d ", 5*rez[lac]);
            rez[lac] = f[lac] = d[lac] = t[lac] = 0;
            for( tt = 1; tt <= time; tt++ )
                dp[lac][tt] = from[lac][tt][0] = from[lac][tt][1] = from[lac][tt][2] = 0;
        }
        
        fscanf(fin, "%d", &n);
    }
    
    fclose(fin);
    fclose(fout);
    return 0;
}
