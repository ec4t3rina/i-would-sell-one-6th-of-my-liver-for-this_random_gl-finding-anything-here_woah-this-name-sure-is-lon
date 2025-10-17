#include <stdio.h>
#include <math.h>

#define NMAX 1002

int main() {
    FILE *fin, *fout;
    fin = fopen("rufe.in", "r");
    fout = fopen("rufe.out", "w");
    
    int n, m, a, b, t;
    
    scanf("%d%d%d%d%d", &n, &m, &a, &b, &t);
    
    st = 0;
    dr = n+m+1;
    while (dr-st>1) {
        mijl = (st+dr)/2;
        
        rez = verif(mijl);
        
        
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
