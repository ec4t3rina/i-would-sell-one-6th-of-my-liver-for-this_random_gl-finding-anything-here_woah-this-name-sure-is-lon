#include <stdio.h>
#include <math.h>

#define NMAX 100002
#define LMAX 1000000001

long long int dim[2][NMAX];
int n;

int verif(long long int lat) {
    int ok, i;
    long long int sum;
    
    ok = 0;
    sum = 0;
    for (i=0; i<n; i++) {
        if (dim[0][i]>=lat || dim[1][i]>=lat) {
            if (dim[0][i]>=lat && dim[1][i]<lat) {
                sum+=dim[1][i];
            }
            if (dim[1][i]>=lat && dim[0][i]<lat) {
                sum+=dim[0][i];
            }
            if (dim[0][i]>=lat && dim[1][i]>=lat) {
                if (dim[0][i]<dim[1][i]) {
                    sum+=dim[1][i];
                } else {
                    sum+=dim[0][i];
                }
            }
        }
    }
    
    if (sum<lat) {
        ok = 1;
    }
    
    return ok;
}

int main() {
    int i;
    long long int lmax, dr, st, mijl;
    
    scanf("%d", &n);
    for (i=0; i<n; i++) {
        scanf("%lld%lld", &dim[0][i], &dim[1][i]);
    }
    
    st = 0;
    dr = LMAX;
    while (dr-st>1) {
        mijl = (st+dr)/2;
        if (verif(mijl)==1) { /// daca nu merge
            dr = mijl;
        } else {
            st = mijl;
        }
    }
    printf("%lld\n", st);
    
    return 0;
}
