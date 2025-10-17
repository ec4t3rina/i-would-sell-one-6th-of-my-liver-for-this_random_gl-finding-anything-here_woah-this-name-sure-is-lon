#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

///#define NMAX 10000000 - SA NU UITI SA INLOCUIESTI
#define NMAX 10000000

char ciur[NMAX+2];
int prim[NMAX+2];
int nrprim;

int calcexp(int p, int n) {
    int rez;
    
    rez = 0;
    while (n>=p) {
        rez += n/p;
        n/=p;
    }
    
    return rez;
}

void precalc() {
    int i, div;
    
    ciur[1] = 1;
    for (div=2; div*div<=NMAX; div++) {
        if (ciur[div]==0) {
            for (i=div*div; i<=NMAX; i+=div) {
                ciur[i] = 1;
            }
        }
    }
    
    nrprim = 0;
    for (i=1; i<=NMAX; i++) {
        if (ciur[i]==0) {
            prim[nrprim] = i;
            nrprim++;
        }
    }
}


int main(void) {
    FILE *fin, *fout;
    fin = fopen("concurs.in", "r");
    fout = fopen("concurs.out", "w");
    
    int t, a, b, c, d, i, div, tt, p, ea, eb, ok, maxi;
    
    precalc();
    
    scanf("%d", &t);
    for (tt=0; tt<t; tt++) {
        scanf("%d%d%d%d", &a, &b, &c, &d);
        
        if (b<d) {
            maxi = d;
        } else {
            maxi = b;
        }
        
        ///calculam exponentul fiec numar prim
        ///nu facem doi vectori, la al doilea calculam exponentul si vedem daca este mai mare sau egal cu cel din primul sir
        ok = 1;
        for (i=0; i<nrprim && prim[i]<=maxi && ok==1; i++) {
            p = prim[i];
            ea = calcexp(p, b) - calcexp(p, a-1);
            eb = calcexp(p, d) - calcexp(p, c-1);
            
            ///printf("\n(%d %d %d)\n", p, ea, eb);
            
            if (eb<ea) {
                ok = 0;
            }
        }
        if (ok==1) {
            printf("DA\n");
        } else {
            printf("NU\n");
        }
    }
    
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
