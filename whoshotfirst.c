#include <stdio.h>
#include <math.h>

int main() {
    long long int x, t, vh, vg, mst;
    
    scanf("%lld%lld%lld%lld", &x, &t, &vh, &vg);
    
    if (x<0) {
        x = -x;
    }
    
    mst = t*vh*vg + 1000*vg;
    
    if (mst*mst > vh*vh*(1000*1000+x*x)) {
        printf("Han");
    } else {
        printf("Greedo");
    }
    
    
    return 0;
}
