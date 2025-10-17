#include <stdio.h>
#include <math.h>

#define NMAX 100002

#define PMAX 100002 ///pathmax


long long int ls[NMAX];
long long int hs[NMAX];

long long int lj[NMAX];
long long int hj[NMAX];

long long int sus[NMAX];
long long int jos[NMAX];

long long int dps[NMAX];
long long int dpj[NMAX];

long long int es[NMAX];
long long int ej[NMAX];

long long int min(long long int a, long long int b) {
    if (a<b) {
        return a;
    }
    return b;
}

long long int modul(long long int a, long long int b) {
    if (a<b) {
        return b-a;
    }
    return a-b;
}



int main() {
    FILE *fin, *fout;
    fin = fopen("superhedgy.in", "r");
    fout = fopen("superhedgy.out", "w");
    
    int n, m, i, lung, j, p;
    long long int rez, ant;
    
    scanf("%d", &n);
    
    lung = 0;
    ant = 1;
    for (i=1; i<=n; i++) {
        scanf("%lld%lld%lld", &ls[i], &hs[i], &es[i]);
        
        lung+=ls[i];
        
        for (j=ant; j<ant+ls[i]; j++) {
            sus[j] = i;
        }
        
        ant += ls[i];
    }
    
    scanf("%d", &m);
    ant = 1;
    for (i=1; i<=m; i++) {
        scanf("%lld%lld%lld", &lj[i], &hj[i], &ej[i]);
        
        for (j=ant; j<ant+lj[i]; j++) {
            jos[j] = i;
        }
        
        ant += lj[i];
    }
    
    sus[0] = jos[0] = hs[0] = hj[0] = 0;
    for (p=1; p<=lung; p++) {
        dps[p] = dps[p-1] + 1 + modul(hs[sus[p]], hs[sus[p-1]]);
        
        dpj[p] = min(dpj[p-1] + 1 + modul(hj[jos[p]], hj[jos[p-1]]), dps[p] + es[sus[p]]+ej[jos[p]]);
        
        dps[p] = min(dps[p], dpj[p] + es[sus[p]]+ej[jos[p]]);
    }
    
//    for (i=1; i<=lung; i++) {
//        printf("%d ", dps[i]);
//    }
//    printf("\n");
//    for (i=1; i<=lung; i++) {
//        printf("%d ", dpj[i]);
//    }
//    printf("\n");
//    printf("\n");
//    
    rez = min(dps[lung]+hs[sus[lung]], dpj[lung]+hj[jos[lung]]);
    
    printf("%lld\n", rez);
    
    fclose(fin);
    fclose(fout);
    return 0;
}
