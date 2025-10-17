#include <stdio.h>
#include <math.h>

long long int fib(long long int k) {
    long long int i, ant, preant, f;
    
    f = 1;
    preant = 1;
    ant = 1;
    for (i=2; i<k; i++) {
        f = preant+ant;
        preant = ant;
        ant = f;
    }
    
    return f;
}

int main() {
    long long int n, r, p, e, ok, i;
    long long int f1, f2;
    
    scanf("%lld%lld", &n, &r);
    
    if (n==1 || n==2) {
        printf("YES");
    } else {
        ok = 0;
        
        f1 = fib(n-1);
        f2 = fib(n-2);
        
        /*
        for (i=1; i<=10; i++) {
            printf("%lld\n", fib(i));
        }*/
        
        for (i=0; i<r && ok==0; i++) {
            scanf("%lld%lld", &p, &e);
            
            if (e%f1!=0 && e%f2!=0) {
                ok = 1;
            }
        }
        if (ok==0) {
            printf("YES");
        } else {
            printf("NO");
        }
    }
    
    return 0;
}
