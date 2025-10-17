#include <stdio.h>

#define NMAX 2002

int main() {
    FILE *fin, *fout;
    fin = fopen("fractii2.in", "r");
    fout = fopen("fractii2.out", "w");
    
    int cer, n, i;

    //fscanf(fin, "%d%d", &cer, &n);
    scanf("%d%d", &cer, &n);
    
    if (cer==1) {
        for (i=0; i<n-1; i++) {
            //fprintf(fout, "%d ", i+1);
            printf("%d ", i+1);
        }
        //fprintf(fout, "%d ", n-1);
        printf("%d ", n-1);
    } else {
        
        
        
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
