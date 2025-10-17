#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

using namespace std;

#define NMAX 802

int dmax[NMAX];

vector<int> edge[NMAX];
vector<int> cost[NMAX];

int f[NMAX];

int maxi;

int max(int a, int b) {
    if (a>b) {
        return a;
    }
    return b;
}

void dfs(int nod) {
    int nou, i;
    
    f[nod] = 1;
    
    if (maxi<dmax[nod]) {
        maxi = dmax[nod];
        ///printf("    %d\n", nod);
    }
    
    for (i=0; i<edge[nod].size(); i++) {
        if (cost[nod][i]<=dmax[1]) {
            nou = edge[nod][i];
            if (f[nou]==0) {
                dfs(nou);
            }
        }
    }
}

int main(void) {
    FILE *fin, *fout;
    fin = fopen("dragoni.in", "r");
    fout = fopen("dragoni.out", "w");
    
    int cer, n, m, i, a, b, d;
    
    scanf("%d%d%d", &cer, &n, &m);
    
    for (i=1; i<=n; i++) {
        scanf("%d", &dmax[i]);
    }
    
    for (i=0; i<m; i++) {
        scanf("%d%d%d", &a, &b, &d);
        edge[a].push_back(b);
        edge[b].push_back(a);
        cost[a].push_back(d);
        cost[b].push_back(d);
    }
    
    maxi = 0;
    dfs(1);
    
    printf("%d\n", maxi);
     


    fclose(fin);
    fclose(fout);
    return 0;
}
