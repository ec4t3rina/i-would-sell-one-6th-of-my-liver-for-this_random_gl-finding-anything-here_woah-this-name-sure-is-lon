#include <iostream>
#include <vector>
#include <stdio.h>
#include <queue>

using namespace std;

#define NMAX 256
#define NCOADA 1024

int n, m;
int lee[NMAX][NMAX];
int coadal[4*NMAX];
int coadac[4*NMAX];

vector<int> edge[65536];

int euler[NMAX];
int cnt;

int m1[NMAX], m2[NMAX], viz[NMAX];

int dlin[4] = {-1, 0, 1, 0};
int dcol[4] = {0, 1, 0, -1};

int prim, ultim;

static inline void enqueue(int l, int c) {
    coadal[ultim] = l;
    coadac[ultim] = c;
    ultim = (ultim+1)%NCOADA;
}

static inline int dequeue() {
    int retval;
    
    retval = coadal[prim] * 256 + coadac[prim];
    prim = (prim+1)%NCOADA;
    
    return retval;
}

static inline int verif(int lin, int col) {
    if (lin<1 || lin>n || col<1 || col>m) {
        return 0;
    }
    return 1;
}

void fill (int lin, int col, int r) {
    if (r==0) {
        lee[lin][col] = -1;
    }
    if (r==1) {
        lee[lin][col] = -1;
        if (verif(lin-1, col)==1) {
            lee[lin-1][col] = -1;
        }
        if (verif(lin+1, col)==1) {
            lee[lin+1][col] = -1;
        }
        if (verif(lin, col-1)==1) {
            lee[lin][col-1] = -1;
        }
        if (verif(lin, col+1)==1) {
            lee[lin][col+1] = -1;
        }
    }
    if (r==2) {
        lee[lin][col] = -1;
        if (verif(lin-1, col)==1) {
            lee[lin-1][col] = -1;
        }
        if (verif(lin+1, col)==1) {
            lee[lin+1][col] = -1;
        }
        if (verif(lin, col-1)==1) {
            lee[lin][col-1] = -1;
        }
        if (verif(lin, col+1)==1) {
            lee[lin][col+1] = -1;
        }
        if (verif(lin-1, col-1)==1) {
            lee[lin-1][col-1] = -1;
        }
        if (verif(lin+1, col+1)==1) {
            lee[lin+1][col+1] = -1;
        }
        if (verif(lin+1, col-1)==1) {
            lee[lin+1][col-1] = -1;
        }
        if (verif(lin-1, col+1)==1) {
            lee[lin-1][col+1] = -1;
        }
        if (verif(lin-2, col)==1) {
            lee[lin-2][col] = -1;
        }
        if (verif(lin+2, col)==1) {
            lee[lin+2][col] = -1;
        }
        if (verif(lin, col-2)==1) {
            lee[lin][col-2] = -1;
        }
        if (verif(lin, col+2)==1) {
            lee[lin][col+2] = -1;
        }
    }
}

void dfs (int nod) {
    vector <int> st;
    int nou, idx;
    
    viz[0] = 0;
    st.push_back(nod);
    while(!st.empty()) {
        nou = st.back();
        idx = 0;
        
        while(!edge[nou].empty() && !viz[idx]) {
            idx = edge[nou].back();
            edge[nou].pop_back();
            
            if (viz[idx]==0) {
                viz[idx] = 1;
                if (m1[idx]!=nou) {
                    st.push_back(m1[idx]);
                } else {
                    st.push_back(m2[idx]);
                }
            }
        }
        
        if (viz[idx]==0) {
            st.pop_back();
            euler[cnt] = nou;
            cnt++;
        }
    }
}


int main() {
    FILE *fin, *fout;
    fin = fopen("cartite.in", "r");
    fout = fopen("cartite.out", "w");
    
    int cer, ls, cs, k, x, y, r, x1, x2, x3, x4, i, retval, ll, cc, l, c, dist, ok, lin, col, d, g, n1, n2;
    
    fscanf(fin, "%d%d%d", &cer, &n, &m);
    ///scanf("%d%d%d", &cer, &n, &m);
    
    ///scanf("%d%d", &ls, &cs);
    fscanf(fin, "%d%d", &ls, &cs);
    
    ///scanf("%d", &k);
    fscanf(fin, "%d", &k);
    for (i=0; i<k; i++) {
        //scanf("%d%d%d", &x, &y, &r);
        fscanf(fin, "%d%d%d", &x, &y, &r);
        fill(x, y, r);
    }
    
    //scanf("%d", &g);
    fscanf(fin, "%d", &g);
    ///citirea aci
    for (i=1; i<=g; i++) {
        //scanf("%d%d%d%d", &x1, &x2, &x3, &x4);
        fscanf(fin, "%d%d%d%d", &x1, &x2, &x3, &x4);
        if (lee[x1][x2]!=-1) {
            lee[x1][x2] = -2;
        }
        if (lee[x3][x4]!=-1) {
            lee[x3][x4] = -2;
        }
        n1 = x1*NMAX+x2;
        n2 = x3*NMAX+x4;
        edge[n1].push_back(i);
        edge[n2].push_back(i);
        m1[i] = n1;
        m2[i] = n2;
    }
    
    for (i=0; i<=n+1; i++) {
        lee[i][0] = lee[i][m+1] = -1;
    }
    for (i=0; i<=m+1; i++) {
        lee[0][i] = lee[n+1][i] = -1;
    }
    
    ok = 0;
    lin = col = d = 0;
    prim = ultim = 0;
    enqueue(ls, cs);
    
    if (lee[ls][cs]==-2) {
        if (cer==1) {
            ///printf("%d %d %d\n", ls, cs, 0);
            fprintf(fout, "%d %d %d\n", ls, cs, 0);
        }
    } else {
        lee[ls][cs] = 1;
        do {
            retval = dequeue();
            l = retval/256;
            c = retval%256;
            //printf("%d %d\n", l, c);
            dist = lee[l][c];
            for (i=0; i<4; i++) {
                ll = dlin[i]+l;
                cc = dcol[i]+c;
                if (lee[ll][cc]==-2) {
                    ok = 1;
                    lin = ll;
                    col = cc;
                    d = dist;
                }
                if (lee[ll][cc]==0 && verif(ll, cc)) {
                    enqueue(ll, cc);
                    lee[ll][cc] = dist+1;
                }
            }
        } while (ok==0 && prim!=ultim);
        
        if (cer==1) {
            ///printf("%d %d %d\n", lin, col, d);
            fprintf(fout, "%d %d %d\n", lin, col, d);
        }
    }
    
    if (cer==2) {
        dfs(lin*NMAX+col);
        
        for (i=0; i<cnt; i++) {
            fprintf(fout, "%d %d\n", euler[i]/NMAX, euler[i]%NMAX);
            //printf("%d %d\n", euler[i]/NMAX, euler[i]%NMAX);
        }
    }
    
    fclose(fin);
    fclose(fout);
    return 0;
}
