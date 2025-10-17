#include <stdio.h>
#include <stdlib.h>

#define MOD 666013

long long int b[2][2];
long long int p[2][2];
long long int aux[2][2];

void expomatrix(int exp) {
    int l, c;
    
    p[0][0] = 1;
    p[0][1] = 0;
    p[1][0] = 0;
    p[1][1] = 1;
    
    while (exp>0) {
        if (exp%2==1) {
            aux[0][0] = (b[0][0]*p[0][0]+b[0][1]*p[1][0])%MOD;
            aux[0][1] = (b[0][0]*p[0][1]+b[0][1]*p[1][1])%MOD;
            aux[1][0] = (b[1][0]*p[0][0]+b[1][1]*p[1][0])%MOD;
            aux[1][1] = (b[1][0]*p[0][1]+b[1][1]*p[1][1])%MOD;
            
            for (l=0; l<2; l++) {
                for(c=0; c<2; c++) {
                    p[l][c] = aux[l][c];
                }
            }
        }
        aux[0][0] = (b[0][0]*b[0][0]+b[0][1]*b[1][0])%MOD;
        aux[0][1] = (b[0][0]*b[0][1]+b[0][1]*b[1][1])%MOD;
        aux[1][0] = (b[1][0]*b[0][0]+b[1][1]*b[1][0])%MOD;
        aux[1][1] = (b[1][0]*b[0][1]+b[1][1]*b[1][1])%MOD;
        
        for (l=0; l<2; l++) {
            for(c=0; c<2; c++) {
                b[l][c] = aux[l][c];
            }
        }
        exp/=2;
    }
}


int main(void) {
    FILE *fin, *fout;
    fin = fopen("invazie.in", "r");
    fout = fopen("invazie.out", "w");
   
    int t, n, tt, sum;
    long long int k1, k2;
    
    fscanf(fin, "%d", &t);
    for (tt=0; tt<t; tt++) {
        fscanf(fin, "%lld%lld%d", &k1, &k2, &n);
        k1%=MOD;
        k2%=MOD;
        
        b[0][0] = k1;
        b[0][1] = k2;
        b[1][0] = k2;
        b[1][1] = k1;
        
        expomatrix(n);
        
        fprintf(fout, "%lld\n", p[0][0]);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
