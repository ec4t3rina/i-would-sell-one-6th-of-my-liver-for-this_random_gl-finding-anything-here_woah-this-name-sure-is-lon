#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define NMAX 1002

int nrc[NMAX];

int main(void) {
    //FILE *fin, *fout;
    //fin = fopen("polihroniade.in", "r");
    //fout = fopen("polihroniade.out", "w");
    
    int cer, t, n, tt, ok, nrl, c, l;
    char ch;
    
    cin >> cer >> t;
    
    if (cer==1) {
        for (tt=0; tt<t; tt++) {
            cin >> n;
            
            ///resetam
            for (c=0; c<n; c++) {
                nrc[c] = 0;
            }
            
            ch = cin.get();
            
            ok = 1;
            for (l=0; l<n; l++) {
                nrl = 0;
                for (c=0; c<n; c++) {
                    ch = cin.get();
                    ch-='0';
                    nrl += ch;
                    nrc[c] += ch;
                }
                if (nrl != n/2) {
                    ok = 0;
                }
                ch = cin.get();
            }
            
            if (ok==0) {
                cout << 0 << "\n";
            } else {
                for (c=0; c<n && ok==1; c++) {
                    if (nrc[c] != n/2) {
                        ok = 0;
                    }
                }
                cout << ok << "\n";
            }
        }
    }
    

    //fclose(fin);
    //fclose(fout);
    return 0;
}

/*
1 3
2
11
11
4
1100
1100
0011
0011
2
10
01
*/
