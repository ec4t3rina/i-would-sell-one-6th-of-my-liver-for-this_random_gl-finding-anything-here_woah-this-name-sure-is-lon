#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

int main(void) {
    FILE *fin, *fout;
    fin = fopen("scotch.in", "r");
    fout = fopen("scotch.out", "w");
    
    int n, m, l, c;
    
    scanf("%d%d", &n, &m);
    
    for (l=1; l<=n; l++) {
        for (c=1; c<=m; c++) {
            
        }
    }
    
    
    
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
