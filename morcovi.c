#include <stdio.h>
#include <math.h>

int gcd(int a, int b) {
    int r;
    
    while (b>0) {
        r = a%b;
        a = b;
        b = r;
    }
    
    return a;
}

int main() {
    FILE *fin, *fout;
    fin = fopen("morcovi.in", "r");
    fout = fopen("morcovi.out", "w");
    
    int n, k, t, tt, d, aux, xy, x, y, sq, rad, nr, cmmdc;
    
    fscanf(fin, "%d", &t);
    
    for (tt=0; tt<t; tt++) {
        fscanf(fin, "%d%d", &n, &k);
        
        sq = sqrt(k);
        
        nr = 0;
        d = 1;
        while (d<=sq && d<=n) {
            if (k%d==0) {
                if (d<=n) {
                    xy = k/d+1;
                    
                    rad = sqrt(xy);
                    
                    x = 1;
                    while (x<=rad) {
                        if (xy%x==0) {
                            y = xy/x;
                            cmmdc = gcd(x, y);
                            if (cmmdc==1 && d*y<=n) {
                                nr++;
                                //printf("%d %d\n", d*x, d*y);
                            }
                        }
                        x++;
                    }

                }
                if (k/d<=n && d!=k/d) {
                    aux = d;
                    d = k/d;
                    
                    xy = k/d+1;
                    
                    rad = sqrt(xy);
                    
                    x = 1;
                    while (x<=rad) {
                        if (xy%x==0) {
                            y = xy/x;
                            cmmdc = gcd(x, y);
                            if (cmmdc==1 && d*y<=n) {
                                nr++;
                                //printf("%d %d\n", d*x, d*y);
                            }
                        }
                        x++;
                    }
                    d = aux;
                }
            }
            d++;
        }
        
        fprintf(fout, "%d\n", nr);
    }
    
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
