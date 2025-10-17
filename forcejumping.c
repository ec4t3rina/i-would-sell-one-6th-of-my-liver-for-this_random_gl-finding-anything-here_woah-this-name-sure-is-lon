#include <stdio.h>
#include <math.h>

int main() {
    int n, max, k, ant, i;
    
    scanf("%d", &n);
    
    scanf("%d", &ant);
    max = ant;
    for (i=1; i<n; i++) {
        scanf("%d", &k);
        if (k-ant>max) {
            max = k-ant;
        }
        ant = k;
    }
    printf("%d", max);
    
    
    return 0;
}
