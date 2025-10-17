#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <math.h>

#define NMAX 31202

using namespace std;

vector<int> edge[NMAX];
vector<int> nre[NMAX];

int look[NMAX];
int idx[NMAX];
int nrlook;

int comp[NMAX];
int sef[NMAX];
int nrcomp;

int me[NMAX];
int mea[NMAX];
int meidx[NMAX];

int rez;

int findsef(int x) {
    if (sef[x]==x) {
        return x;
    }
    return findsef(sef[x]);
}

void dfs(int nod) {
    int i, nou;
    
    comp[nod] = nrcomp;
    rez++;
    
    for (i=0; i<edge[nod].size(); i++) {
        nou = edge[nod][i];
        if (comp[nou]==0) {
            if (nre[nod][i]==0) {
                dfs(nou);
            }
        }
    }
}

void myqsort(int begin, int end) {
    int aux, b, e, pivot;
    
    b = begin;
    e = end;
    pivot = me[(b+e)/2];
    
    while (me[b]<pivot) {
        b++;
    }
    
    while (me[e]>pivot) {
        e--;
    }
    
    while (b<e) {
        aux = me[b];
        me[b] = me[e];
        me[e] = aux;
        aux = mea[b];
        mea[b] = mea[e];
        mea[e] = aux;
        aux = meidx[b];
        meidx[b] = meidx[e];
        meidx[e] = aux;
        
        do {
            b++;
        } while (me[b]<pivot);
        do {
            e--;
        } while (me[e]>pivot);
    }
    
    if (begin<e) {
        myqsort(begin, e);
    }
    if (e+1 < end) {
        myqsort(e+1, end);
    }
}

int main(void) {
    FILE *fin, *fout;
    fin = fopen("ninjago.in", "r");
    fout = fopen("ninjago.out", "w");
    
    int cer, n, m, i, a, b, j, nr, nrme;
    char ch;
    
    scanf("%d%d%d", &cer, &n, &m);
    
    nrme = 0;
    for (i=0; i<m; i++) {
        scanf("%d%d", &a, &b);
        edge[a].push_back(b);
        edge[b].push_back(a);
        
        nr = 0;
        ch = fgetc(stdin);
        for (j=0; j<4; j++) {
            ch = fgetc(stdin);
            if (ch=='E') {
                nr++;
            }
        }
        nre[a].push_back(nr);
        nre[b].push_back(nr);
        
        if (nr>0) {
            me[nrme] = nr;
            mea[nrme] = a;
            meidx[nrme] = (int)edge[a].size()-1;
            nrme++;
        }
    }
    
    if (cer==1) {
        rez = 0;
        nrcomp = 1;
        dfs(1);
        printf("%d\n", rez);
    } else {
        /// acum facem subpct b
        for (i=1; i<=n; i++) {
            sef[i] = i;
        }

        nrcomp = 1;
        dfs(1);
        for (i=2; i<=n; i++) {
            if (comp[i]==0) {
                nrcomp++;
                dfs(i);
            }
        }
        
        printf("%d\n", nrcomp-1);
        ///sortam acum vectorul ala nebun
        myqsort(0, nrme-1);
        
        nr = 0;
        for (i=0; i<nrme && nrcomp>1; i++) {
            a = mea[i];
            b = edge[a][meidx[i]];
            
            if (findsef(comp[a])!=findsef(comp[b])) {
                if (findsef(comp[a])<findsef(comp[b])) {
                    sef[findsef(comp[a])] = sef[findsef(comp[b])];
                } else {
                    sef[findsef(comp[b])] = sef[findsef(comp[a])];
                }
                nr += me[i];
                nrcomp--;
            }
        }
        
        printf("%d\n", nr);
    }
    
    
    fclose(fin);
    fclose(fout);
    return 0;
}
