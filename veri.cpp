#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define NMAX 5002

vector<int> edge[NMAX];

int max(int a, int b) {
    if (a>b) {
        return a;
    }
    return b;
}

int main(void) {
    FILE *fin, *fout;
    fin = fopen("veri.in", "r");
    fout = fopen("veri.out", "w");
    
    int cer, n, m, s, a, b, x, y, i, rez;
    
    fscanf(fin, "%d%d%d%d%d%d", &cer, &n, &m, &s, &a, &b);
    
    if (cer==1) {
        for (i=0; i<m; i++) {
            fscanf(fin, "%d%d", &x, &y);
        }
        
        rez = max(n+(n+a-s)%n, n+(n+b-s)%n);
        
        fprintf(fout, "%d\n", rez);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
