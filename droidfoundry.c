#include <stdio.h>
#include <math.h>

#define ALFAMAX 30
#define NMAX 1000

int poz[ALFAMAX][NMAX];
int nr[ALFAMAX];
int f[ALFAMAX];

int main() {
    char ch;
    int p, n, ok, lastpoz, i, alfa, dr, st, mijl, miau;
    
    p = 0;
    ch = fgetc(stdin);
    while (ch!='\n') {
        poz[ch-'A'][nr[ch-'A']] = p;
        nr[ch-'A']++;
        p++;
        ch = fgetc(stdin);
    }
    
    scanf("%d", &n);
    ch = fgetc(stdin); /// citim '\n'
    for (i=0; i<n; i++) {
        ch = fgetc(stdin);
        ok = 0;
        lastpoz = -1;
        while (ch!='\n') {
            miau = 0;
            if (f[ch-'A']+1>nr[ch-'A']) {
                ok = 1;
            } else {
                if (poz[ch-'A'][f[ch-'A']]<=lastpoz) {
                    if (poz[ch-'A'][nr[ch-'A']-1]<=lastpoz) {
                        ok = 1;
                    } else {
                        st = f[ch-'A'];
                        dr = nr[ch-'A'];
                        while (dr-st>1) {
                            mijl = (st+dr)/2;
                            if (poz[ch-'A'][mijl]>lastpoz) {
                                dr = mijl;
                            } else {
                                st = mijl;
                            }
                        }
                        f[ch-'A'] = dr;
                        miau = 1;
                    }
                }
                lastpoz = poz[ch-'A'][f[ch-'A']];
            }
            if (miau==0) {
                f[ch-'A']++;
            }
            ///printf("\n%c %d", ch, f[ch-'A']);
            ch = fgetc(stdin);
        }
        
        if (ok==0) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
        for (alfa=0; alfa<ALFAMAX; alfa++) {
            f[alfa] = 0;
        }
    }
    
    
    return 0;
}
