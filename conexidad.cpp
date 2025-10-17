#include <iostream>
#include <vector>
#include <stdio.h>
#include <queue>

using namespace std;

#define NMAX 102
#define MMAX 5052
#define INF 1000000003

vector<int> edge[NMAX];
vector<int> conex[NMAX];

int rez1[MMAX];
int rez2[MMAX];
int nrm;

int ord[NMAX];

int viz[NMAX];

int nrcomp;
int comp[NMAX]; /// numarul comp conexe din care face parte
int extra[NMAX]; ///cate noduri extra sunt legate de asta

void dfs(int nod) {
    int i, nou;
    
    comp[nod] = nrcomp;
    
    conex[nrcomp].push_back(nod);
    
    for (i=0; i<edge[nod].size(); i++) {
        nou = edge[nod][i];
        if (comp[nou]==0) {
            dfs(nou);
        }
    }
}

int main() {
    //FILE *fin, *fout;
    //fin = fopen("conexidad.in", "r");
    //fout = fopen("conexidad.out", "w");
    
    int n, m, x, y, i, maxextra, nrc, nr1, nrmari, sum, first, last, idx, nr, ant;
    
    //fscanf(fin, "%d%d", &n, &m);
    scanf("%d%d", &n, &m);
    
    for (i=0; i<m; i++) {
        scanf("%d%d", &x, &y);
        //fscanf(fin, "%d%d", &x, &y);
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    
    if (m==0) {
        if (n==2) {
            maxextra = 1;
        } else {
            maxextra = 2;
        }
        printf("%d\n%d\n", maxextra, n-1);
        for (i=1; i<n; i++) {
            printf("%d %d\n", i, i+1);
        }
    } else {
        
        nrcomp = 1;
        for (i=1; i<=n; i++) {
            if (comp[i]==0) {
                dfs(i);
                nrcomp++;
            }
        }
        nrcomp--;
        
        nr1 = 0;
        nrmari = 0;
        sum = 0;
        for (i=1; i<=nrcomp; i++) {
            if (conex[i].size()==1) {
                nr1++;
            } else if (conex[i].size()>1) {
                nrmari++;
                sum+=conex[i].size();
            }
        }
        
        if (nr1==0) {
            maxextra = 1;
        } else {
            if (nr1>sum-2*(nrmari-1)) {
                maxextra = 2;
            } else {
                maxextra = 1;
            }
        }
        
        printf("%d\n%d\n", maxextra, nrcomp-1);
        //fprintf(fout, "%d\n%d\n", maxextra, nrcomp-1);
        
        if (nrmari == 1) {
            idx = 0;
            for (i=1; i<=nrcomp; i++) {
                if (conex[i].size()>1) {
                    idx = i;
                }
            }
            
            if (maxextra == 1) {
                nr = 0;
                for (i=1; i<=n; i++) {
                    if (comp[i]!=idx) {
                        ///fprintf(fout, "%d %d\n", i, conex[idx][nr]);
                        printf("%d %d\n", i, conex[idx][nr]);
                        nr++;
                    }
                }
            } else {
                i=1;
                while (comp[i]==idx && i<=n) {
                    i++;
                }
                first = i;
                //fprintf(fout, "%d %d\n", first, conex[idx][0]);
                printf("%d %d\n", first, conex[idx][0]);
                ant = first;
                for (i=first+1; i<=n; i++) {
                    if (comp[i]!=idx) {
                        //fprintf(fout, "%d %d\n", ant, i);
                        printf("%d %d\n", ant, i);
                        ant = i;
                    }
                }
            }
        } else {
            ///lant intre alea
            i=1;
            while (i<=nrcomp && conex[i].size()==1) {
                i++;
            }
            first = i;
            ant = i;
            
            for (i=first+1; i<=nrcomp; i++) {
                if (conex[i].size()>1) {
                    ///fprintf(fout, "%d %d\n", conex[ant][1], conex[i][0]);
                    printf("%d %d\n", conex[ant][1], conex[i][0]);
                    extra[conex[ant][1]] = 1;
                    extra[conex[i][0]] = 1;
                    ant = i;
                }
            }
            
            if (maxextra==1) {
                nr = 0;
                for (i=1; i<=n; i++) {
                    if (extra[i]==0 && conex[comp[i]].size()>1) {
                        ord[nr] = i;
                        nr++;
                    }
                }
                nr = 0;
                for (i=1; i<=n; i++) {
                    if (conex[comp[i]].size()==1) {
                        ///fprintf(fout, "%d %d\n", i, ord[nr]);
                        printf("%d %d\n", i, ord[nr]);
                        nr++;
                    }
                }
            } else {
                i=1;
                while (i<=nrcomp && conex[i].size()>1) {
                    i++;
                }
                
                ///fprintf(fout, "%d %d\n", conex[first][0], conex[i][0]);
                printf("%d %d\n", conex[first][0], conex[i][0]);
                ant = i;
                for (i=ant+1; i<=nrcomp; i++) {
                    if (conex[i].size()==1) {
                        ///fprintf(fout, "%d %d\n", conex[ant][0], conex[i][0]);
                        printf("%d %d\n", conex[ant][0], conex[i][0]);
                        ant = i;
                    }
                }
            }
        }
    }
    
    //fclose(fin);
    //fclose(fout);
    return 0;
}
