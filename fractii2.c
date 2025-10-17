#include <stdio.h>
#include <math.h>

#define NMAX 1002
#define INF 1000000007
#define MOD 1000000007

int main() {
    FILE *fin, *fout;
    fin = fopen("fractii2.in", "r");
    fout = fopen("fractii2.out", "w");
    
    int cer, n, i;
    long long int p2;
    
    fscanf(fin, "%d%d", &cer, &n);
    
    if (cer==1) {
        for (i=1; i<=n-1; i++) {
            fprintf(fout, "%d ", i);
        }
        fprintf(fout, "%d ", n-1);
    } else {
        
        
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
