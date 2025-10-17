#include <stdio.h>
#include <math.h>


char nrop[10];

int main() {
    int q, qq;
    unsigned long long int x;
    
    nrop[0] = 0;
    nrop[1] = nrop[5] = nrop[8] = 2;
    nrop[2] = nrop[3] = nrop[4] = nrop[6] = nrop[7] = 1;
    
    scanf("%d", &q);
    for (qq=0; qq<q; qq++) {
        scanf("%llu", &x);
        x = (int)(x%9);
        printf("%d\n", nrop[x]);
    }
    
    
    return 0;
}
