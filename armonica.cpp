#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

long long int divz[50001];
long long int reza[50001];
long long int rezb[50001];

long long int gcd(long long int a, long long int b) {
    long long int r;
    
    while (b>0) {
        r = a%b;
        a = b;
        b = r;
    }
    
    return a;
}

int main(void) {
    FILE *fin, *fout;
    fin = fopen("armonica.in", "r");
    fout = fopen("armonica.out", "w");
    
    long long int b, sq, d, cmmdc, x, y;
    int nrdiv, i, j, nr;
    
    scanf("%lld", &b);
    sq = sqrt(b);
    
    d = 1;
    nrdiv = 0;
    while (d<=sq) {
        if (b%d==0) {
            if (d*d<b) {
                divz[nrdiv] = d;
                nrdiv++;
                divz[nrdiv] = b/d;
                nrdiv++;
            }
        }
        d++;
    }
    
    nr = 0;
    for (i=0; i<nrdiv; i++) {
        for (j=0; j<nrdiv; j++) {
            x = divz[i];
            y = divz[j];
            cmmdc = gcd(x, y);
            if (cmmdc==1) {
                d = (((x+y)*b)/(x*y))/2;
                if (2*d*x*y == (x+y)*b) {
                    reza[nr] = d*x;
                    rezb[nr] = d*y;
                    nr++;
                }
            }
        }
    }
    
    printf("%d\n", nr);
    for (i=0; i<nr; i++) {
        printf("%lld %lld\n", reza[i], rezb[i]);
    }
    
    
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
