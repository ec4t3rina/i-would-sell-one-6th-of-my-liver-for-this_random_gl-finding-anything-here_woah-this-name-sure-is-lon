#include <stdio.h>
#include <math.h>

#define NMAX 100002

int euclid(int a, int b) {
    int r;
    while (b>0) {
        r = a%b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    int q, qq, a, b, c, d, s, t, aa, bb, cc, dd, cmmdc, nr, xx, yy, x, y;
    
    scanf("%d", &q);
    for (qq=0; qq<q; qq++) {
        scanf("%d%d%d%d%d%d", &a, &b, &c, &d, &s, &t);
        cmmdc = euclid(b, d);
        aa = a*d/cmmdc;
        bb = b*d/cmmdc;
        cc = c*b/cmmdc;
        dd = b*d/cmmdc;
        
        a = aa;
        b = bb;
        c = cc;
        d = dd;
        
        y = b;
        nr = 0;
        for (x=a; x<=c; x++) {
            cmmdc = euclid(x, y);
            xx = x/cmmdc;
            yy = y/cmmdc;
            nr += t/yy - (s-1)/yy;
        }
        printf("%d\n", nr);
    }
    
    return 0;
}
