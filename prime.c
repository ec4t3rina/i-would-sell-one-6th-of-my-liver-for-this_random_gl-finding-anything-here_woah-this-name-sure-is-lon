#include <stdio.h>
#include <math.h>

#define NMAX 50002

char ciur[NMAX];

int main() {
    int n, i, j, d, nr;
    
    scanf("%d", &n);
    for (d=2; d*d<=n; d++) {
        if (ciur[d]==0) {
            for (i=d*d; i<=n; i+=d) {
                ciur[i] = 1;
            }
        }
    }
    
    nr = 0;
    for (i=2; i<=n/3; i++) {
        if (ciur[i]==0) {
            for (j=i; j<=n-i; j++) {
                if (ciur[j]==0) {
                    if (n-i-j>=j && ciur[n-i-j]==0) {
                        nr++;
                    }
                }
            }
        }
    }
    printf("%d", nr);
    
    return 0;
}
