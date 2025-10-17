#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define NMAX 100002

int t[NMAX];
int cn[NMAX];

/// la fiecare comanda facuta:
/// ne uitam la timpul comandei
/// adaugam in heap-ul respectiv toate comenzile facute inainte de un timp t+d (toti aia care asteapta o comanda) - ii cautam cu cautare binara
/// vedem de la ce poz am adaugat ultima oara in heap
/// (adaugam nr mesei in heap)
/// scoatem minimul etc
/// vedem cand isi primesc comanda cu ce numar aia

int main(void) {
    FILE *fin, *fout;
    fin = fopen("ramen.in", "r");
    fout = fopen("ramen.out", "w");
    
    int lastadded, n, d, i, timp, mijl;
    
    scanf("%d%d", &n, &d);
    
    for (i=0; i<n; i++) {
        scanf("%d%d", &t[i], &cn[i]);
    }
    
    lastadded = -1;
    
    for (i=0; i<n; i++) {
        timp = t[i]+d;
        
        st = lastadded+1;
        dr = n;
        while (dr-st>1) {
            mijl = (st+dr/2);
            
            
            
        }
    }
    
    
    for (i=0; i<n; i++) {
        printf("%d\n", rez[i]);
    }
    
    fclose(fin);
    fclose(fout);
    return 0;
}
