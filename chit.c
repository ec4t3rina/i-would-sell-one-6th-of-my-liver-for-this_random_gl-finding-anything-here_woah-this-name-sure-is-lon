#include <stdio.h>
#include <math.h>

#define NMAX 100002

int v[NMAX];

int main() {
    int n, m, mm, a, b, ok, i;
    
    scanf("%d%d", &n, &m);
    for (mm=0; mm<m; mm++) {
        scanf("%d%d", &a, &b);
        v[a]++;
        v[b]--;
    }
    
    ok = 0;
    for (i=1; i<=n && ok==0; i++) {
        if (v[i]!=0) {
            ok = 1;
        }
    }
    
    if (ok==0) {
        printf("Chit");
    } else {
        printf("Datorii");
    }
    
    
    return 0;
}
