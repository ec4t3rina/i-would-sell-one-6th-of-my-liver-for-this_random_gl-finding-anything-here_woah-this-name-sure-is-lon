#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

#define NMAX 2002

vector<int> tree[NMAX];
char valid[NMAX][NMAX];

int m1[NMAX];
int m2[NMAX];

int sum[NMAX];

int f[NMAX];
int comp;

int nrc[3];

void dfs(int nod) {
    int nou, i;
    
    f[nod] = comp;
    nrc[comp]++;
    
    for (i=0; i<tree[nod].size(); i++) {
        nou = tree[nod][i];
        if (f[nou]==0 && valid[nou][nod]==0) {
            dfs(nou);
        }
    }
}

int idk(int nod) {
    int nou, i, nrap;
    
    f[nod] = 1;
    
    nrap = 0;
    for (i=0; i<tree[nod].size(); i++) {
        nou = tree[nod][i];
        if (f[nou]==0 && valid[nou][nod]==0) {
            nrap++;
            sum[nod] += idk(nou);
        }
    }
    sum[nod]++;
    
    return sum[nod];
}

int main(void) {
    FILE *fin, *fout;
    fin = fopen("paprika.in", "r");
    fout = fopen("paprika.out", "w");
    
    int n, i, a, b, nod, fixat, start, total, val1, val2, maxi, mini, d, dmin, nrm;
    
    scanf("%d", &n);
    
    dmin = n;
    
    for (i=0; i<n-1; i++) {
        scanf("%d%d", &a, &b);
        m1[i] = a;
        m2[i] = b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
    
    for (nrm=0; nrm<n-1; nrm++) {
        a = m1[nrm];
        b = m2[nrm];
        valid[a][b] = valid[b][a] = 1;
        
        comp = 1;
        for (nod=1; nod<=n; nod++) {
            if (f[nod] == 0) {
                dfs(nod);
                comp++;
            }
        }
        
        if (nrc[1]<nrc[2]) {
            fixat = nrc[1];
            
            start = 1;
            while (f[start]==1) {
                start++;
            }
        } else {
            fixat = nrc[2];
            
            start = 1;
            while (f[start]==2) {
                start++;
            }
        }
        
        for (i=1; i<=n; i++) {
            f[i] = 0;
        }
        
        total = idk(start);
        
        for (i=1; i<=n; i++) {
            val1 = sum[i];
            val2 = total-sum[i];
            
            maxi = max(fixat, max(val1, val2));
            mini = min(fixat, min(val1, val2));
            
            d = maxi-mini;
            if (d<dmin) {
                dmin = d;
                ///printf("%d %d %d\n", fixat, val1, val2);
            }
        }
        
        /*
        printf("\n");
        for (i=1; i<=n; i++) {
            printf("%d ", sum[i]);
        }*/

        valid[a][b] = valid[b][a] = 0;
        for (i=1; i<=n; i++) {
            f[i] = 0;
            sum[i] = 0;
        }
        nrc[1] = nrc[2] = 0;
    }
    
    printf("%d\n", dmin);
    
    fclose(fin);
    fclose(fout);
    return 0;
}
