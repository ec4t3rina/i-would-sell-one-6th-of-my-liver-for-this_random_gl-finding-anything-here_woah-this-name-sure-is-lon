#include <iostream>
#include <vector>
#include <stdio.h>
#include <queue>

using namespace std;

#define NMAX 300002
#define INF 1000000003

vector<int> edge[NMAX];
vector<int> cost[NMAX];

int dist[NMAX];
int viz[NMAX];

int n;

void dfs(int nod) {
    int i, nou, c;
    
    for (i=0; i<edge[nod].size(); i++) {
        nou = edge[nod][i];
        c = cost[nod][i];
        if (dist[nou]==INF || dist[nou]>dist[nod]+c) {
            dist[nou] = dist[nod]+c;
            dfs(nou);
        }
    }
}

int mindist() {
    int min, idx, nod;
    
    min = INF;
    idx = 0;
    for (nod=1; nod<=n; nod++) {
        if (viz[nod]==0 && dist[nod]<=min) {
            min = dist[nod];
            idx = nod;
        }
    }
    
    return idx;
}

void dijkstra() {
    int mini, j, c, i, nou;
    
    for (i=2; i<=n; i++) {
        mini = mindist();
        viz[mini] = 1;
        
        for (j=0; j<edge[mini].size(); j++) {
            nou = edge[mini][j];
            c = cost[mini][j];
            if (viz[nou]==0 && dist[mini]!=INF && dist[nou]>dist[mini]+c) {
                dist[nou] = dist[mini] + c;
            }
        }
    }
}



int main() {
    //FILE *fin, *fout;
    //fin = fopen("ateleport.in", "r");
    //fout = fopen("ateleport.out", "w");
    
    int m, p, l, k, i, x, y, t, rez;
    
    //fscanf(fin, "%d%d%d%d%d", &n, &m, &p, &l, &k);
    scanf("%d%d%d%d%d", &n, &m, &p, &l, &k);
    
    for (i=0; i<m; i++) {
        scanf("%d%d%d", &x, &y, &t);
        //fscanf(fin, "%d%d%d", &x, &y, &t);
        edge[x].push_back(y);
        edge[y].push_back(x);
        cost[x].push_back(t);
        cost[y].push_back(t);
    }
    
    for (i=1; i<=n; i++) {
        dist[i] = INF;
    }
    
    dist[1] = 0;
    dijkstra();
    
    printf("%d\n", dist[n]);


    
    //fclose(fin);
    //fclose(fout);
    return 0;
}
