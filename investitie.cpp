#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define NMAX 100002

int v[NMAX];
int f[NMAX];
int poz[NMAX];

vector<int> ciclu[NMAX];
vector<long long int> scic[NMAX];

long long int sc[NMAX];

int main(void) {
    FILE *fin, *fout;
    fin = fopen("investitie.in", "r");
    fout = fopen("investitie.out", "w");
    
    int n, m, i, nrc, start, q, zi, zf, ci, cf, qq, c, multi, sz, nr, j;
    long long int sum, si, sf;
    
    scanf("%d%d", &n, &m);
    
    for (i=1; i<=n; i++) {
        scanf("%d", &v[i]);
    }
    
    for (i=1; i<=n; i++) {
        f[i] = -1;
    }
    
    nrc = 0;
    for (i=1; i<=n; i++) {
        j = i;
        i = v[i];
        if (f[i]==-1) {
            start = i;
            f[i] = nrc;
            nr = 0;
            j = i;
            do {
                poz[i] = nr;
                nr++;
                ciclu[nrc].push_back(i);
                sc[nrc]+=i;
                scic[nrc].push_back(sc[nrc]);
                i = v[i];
                f[i] = nrc;
            } while (i!=start);
            i = j;
            nrc++;
        }
        i = j;
    }
    
    scanf("%d", &q);
    for (qq=0; qq<q; qq++) {
        scanf("%d%d%d%d", &zi, &zf, &ci, &cf);
        zi--;
        
        sum = 0;
        for (c=ci; c<=cf; c++) {
            sz = (int)ciclu[f[c]].size();
            
            si = 0; /// suma de la ziua 1 la ziua i-1
            multi = zi/sz;
            si = multi*sc[f[c]];
            
            si += scic[f[c]][(poz[v[c]]+zi%sz+sz-1)%sz] - scic[f[c]][(poz[v[c]]+sz-1)%sz];
//            for (i=poz[v[c]]; i<poz[v[c]]+zi%sz; i++) {
//                si+=ciclu[f[c]][i%sz];
//            }
        
            sf = 0; /// suma de la ziua 1 la ziua f
            multi = zf/sz;
            sf = multi*sc[f[c]];
            sf += scic[f[c]][(poz[v[c]]+zf%sz+sz-1)%sz];
            if (poz[v[c]]!=0) {
                sf -= scic[f[c]][(poz[v[c]]+2*sz-1)%sz];
            }
//            for (i=poz[v[c]]; i<poz[v[c]]+zf%sz; i++) {
//                sf+=ciclu[f[c]][i%sz];
//            }
            
            sum+=(sf-si);
        }
        
        printf("%lld\n", sum);
    }
    
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}

/*
 8 3
 3 1 7 2 6 4 5 8
 1
 1 2 1 4
 */
