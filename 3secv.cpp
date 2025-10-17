#include <stdio.h>
#include <stdlib.h>
#include <iostream>

using namespace std;

int main(void) {
    FILE *fin, *fout;
    fin = fopen("3secv.in", "r");
    fout = fopen("3secv.out", "w");
    
    int a, b, c, t, tt, n, i, lung, lmax, pa, pb, pc, x, l, ok;
    
    scanf("%d", &t);
    
    for (tt=0; tt<t; tt++) {
        scanf("%d", &n);
        
        lmax = 0;
        scanf("%d", &a);
        pa = 0;
        b = c = -1;
        pb = pc = 0;
        l = 1;
        for (i=1; i<n; i++) {
            scanf("%d", &x);
            if (x==a) {
                pa = i;
                l++;
                ok = 0;
            } else {
                if (b==-1) {
                    b = x;
                    pb = i;
                    l++;
                    ok = 0;
                } else if (c==-1) {
                    c = x;
                    pc = i;
                    l++;
                    ok = 0;
                } else if (x==b) {
                    pb = i;
                    l++;
                    ok = 0;
                } else if (x==c) {
                    pc = i;
                    l++;
                    ok = 0;
                } else {
                    ok = 1;
                    l--;
                    if (lmax<l) {
                        lmax = l;
                    }
                    if (pa<pb && pa<pc) {
                        a = x;
                        if (i-pa>lmax) {
                            lmax = i-pa;
                            l = i-pa;
                        }
                        pa = i;
                    } else if (pb<pa && pb<pc) {
                        b = x;
                        if (i-pb>lmax) {
                            lmax = i-pb;
                            l = i-pb;
                        }
                        pb = i;
                    } else if (pc<pa && pc<pb) {
                        c = x;
                        if (i-pc>lmax) {
                            lmax = i-pc;
                            l = i-pc;
                        }
                        pc = i;
                    }
                }
            }
        }
        if (l>lmax) {
            lmax = l;
        }
        if (pa<pb && pa<pc) {
            if (n-pa>lmax) {
                lmax = i-pa;
            }
        } else if (pb<pa && pb<pc) {
            if (n-pb>lmax) {
                lmax = i-pb;
            }
        } else if (pc<pa && pc<pb) {
            if (n-pc>lmax) {
                lmax = i-pc;
            }
        }
        
        printf("%d\n", lmax);
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
