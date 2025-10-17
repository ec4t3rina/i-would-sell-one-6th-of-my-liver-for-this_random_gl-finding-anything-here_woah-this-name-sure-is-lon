#include <stdio.h>

#define NMAX 27
#define TMAX 300

int dp[NMAX][TMAX];
int rez[NMAX][TMAX];
int f[NMAX];
int d[NMAX];
int t[NMAX];
int sp[NMAX];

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

    int n, h, i, lac, tmp, minus, nrptot, nrp, k, pesti, maxi, idx, ant, rezant;

    fscanf(fin, "%d", &n);
    while(n>0) {
        fscanf(fin, "%d", &h);
        h*=12;
        for(i=0; i<n; i++) {
            fscanf(fin, "%d", &f[i]);
        }
        for(i=0; i<n; i++) {
            fscanf(fin, "%d", &d[i]);
        }
        for(i=0; i<n-1; i++) {
            fscanf(fin, "%d", &t[i]);
        }

        nrptot = 0;
        nrp = f[n-1];
        minus = 0;
        for (tmp=h-1; tmp>=0; tmp--) {
            nrp = f[n-1]-minus;
            if (nrp<0) {
                nrp = 0;
            }
            nrptot+=nrp;
            dp[n-1][tmp] = nrptot;
            rez[n-1][tmp] = h-tmp;
            minus+=d[n-1];
        }

        for (lac=n-2; lac>=0; lac--) {
            for (tmp=h-1; tmp>=0; tmp--) {
                nrptot = 0;
                minus = 0;
                dp[lac][tmp]=-1;
                for (k=0; k<=h-tmp; k++) {
                    if (tmp+k+t[lac]<h) {
                        pesti = dp[lac+1][tmp+k+t[lac]]+nrptot;
                    } else {
                        pesti = nrptot;
                    }
                    if (pesti>=dp[lac][tmp]) {
                        dp[lac][tmp] = pesti;
                        rez[lac][tmp] = k;
                    }
                    nrp = f[lac]-minus;
                    if (nrp<0) {
                        nrp = 0;
                    }
                    nrptot += nrp;
                    minus+=d[lac];
                }
            }
        }

        maxi = 0;
        for (lac=0; lac<n; lac++) {
            for (tmp=0; tmp<h; tmp++) {
                maxi = max(dp[lac][tmp], maxi);
            }
        }

        fprintf(fout, "%d\n", maxi);

        fprintf(fout, "%d ", 5*rez[0][0]);
        ant = 0;
        rezant = rez[0][0];
        for (lac=1; lac<n; lac++) {
            idx = ant + rezant + t[lac-1];
            if (idx>=h) {
                fprintf(fout, "%d ", 0);
                idx = h+1;
            } else {
                fprintf(fout, "%d ", 5*rez[lac][idx]);
                rezant = rez[lac][idx];
            }
            ant = idx;
        }
        fprintf(fout, "\n");

        fscanf(fin, "%d", &n);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
