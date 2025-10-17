#include <stdio.h>
#include <math.h>

#define NMAX 100001
#define MOD 1000000007
#define LOGMAX 64

int f[LOGMAX];

int main() {
    int n, i, k, lg;
    long long int rez;
    
    scanf("%d", &n);
    for (i=0; i<n; i++) {
        scanf("%d", &k);
        lg=0;
        while(k>0) {
            k/=2;
            lg++;
        }
        f[lg]++;
    }
    
    rez=1;
    for (i=0; i<LOGMAX; i++) {
        rez = rez*(long long)(f[i]+1);
        rez%=MOD;
    }
    rez--;
    
    printf("%lld", rez);
    
    return 0;
}
