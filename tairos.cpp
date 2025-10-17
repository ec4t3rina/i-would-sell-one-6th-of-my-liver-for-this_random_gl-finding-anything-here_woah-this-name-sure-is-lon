#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define DMAX 10002
#define NMAX 102
#define MOD 1000000007

vector<long long int> tree[NMAX];

long long int dpn[DMAX+NMAX]; /// dpnoduri
long long int dpf[DMAX+NMAX]; /// dpfrunze

long long int frunze[NMAX]; /// pe ce niveluri sunt frunzele
long long int noduri[NMAX]; /// pe ce niveluri sunt nodurile

int nrf, nrn;

void determina (long long int father, long long int nod, int h) {
    long long int nou;
    int i;
    
    if (nod!=1) {
        if (tree[nod].size()==1) { /// daca este frunza
            frunze[nrf] = h;
            nrf++;
        } else {
            noduri[nrn] = h;
            nrn++;
        }
    }
    
    for (i=0; i<tree[nod].size(); i++) {
        nou = tree[nod][i];
        if (nou!=father) {
            determina(nod, nou, h+1);
        }
    }
}



int main(void) {
    FILE *fin, *fout;
    fin = fopen("tairos.in", "r");
    fout = fopen("tairos.out", "w");
    
    int n, lvl, i, a, b, j;
    long long int sum;
    
    scanf("%d%d", &n, &lvl);
    
    for (i=0; i<n-1; i++) {
        scanf("%d%d", &a, &b);
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
    
    determina(0, 1, 0);
    
    for (i=0; i<nrf; i++) {
        dpf[frunze[i]]++;
    }
    for (i=0; i<nrn; i++) {
        dpn[noduri[i]]++;
    }
    
    for (i=1; i<lvl; i++) {
        dpf[i]%=MOD;
        dpn[i]%=MOD;
        for (j=0; j<nrf; j++) {
            dpf[i+frunze[j]] += dpf[i];
            dpf[i+frunze[j]]%=MOD;
        }
        for (j=0; j<nrn; j++) {
            dpn[i+noduri[j]] += dpf[i];
            dpn[i+noduri[j]]%=MOD;
        }
    }
    
    sum = dpn[lvl]+dpf[lvl];
    sum%=MOD;
    
    printf("%lld\n", sum);
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
