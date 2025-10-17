#include <stdio.h>
#include <stdlib.h>
#include <iostream>

#define NMAX 200002

using namespace std;

int s[NMAX];
int p[NMAX];

int heap[NMAX];
int idx[NMAX];
int parc[NMAX];
int heapsize;

static inline int parent(int i) {
    return (i-1)/2;
}
static inline int left(int i) {
    return i*2+1;
}
static inline int right(int i) {
    return i*2+2;
}

void upheap (int nod) {
    int aux;
    while (nod>0 && heap[parent(nod)]>heap[nod]) {
        aux = heap[parent(nod)];
        heap[parent(nod)] = heap[nod];
        heap[nod] = aux;
        aux = idx[parent(nod)];
        idx[parent(nod)] = idx[nod];
        idx[nod] = aux;
        aux = parc[parent(nod)];
        parc[parent(nod)] = parc[nod];
        parc[nod] = aux;
        nod = parent(nod);
    }
}

void insert(int value, int i, int poz) {
    heap[heapsize] =  value;
    idx[heapsize] = i;
    parc[heapsize] = poz;
    heapsize++;
    upheap(heapsize-1);
}

void downheap(int nod) {
    int dr, st, mini, aux;
    
    mini = nod;
    st = left(nod);
    dr = right(nod);
    
    if (st<heapsize && heap[st]<heap[mini]) {
        mini = st;
    }
    if (dr<heapsize && heap[dr]<heap[mini]) {
        mini = dr;
    }
    
    if (nod!=mini) {
        aux = heap[mini];
        heap[mini] = heap[nod];
        heap[nod] = aux;
        aux = idx[mini];
        idx[mini] = idx[nod];
        idx[nod] = aux;
        aux = parc[mini];
        parc[mini] = parc[nod];
        parc[nod] = aux;
    }
}

void extractmin() {
    heapsize--;
    heap[0] = heap[heapsize];
    idx[0] = idx[heapsize];
    parc[0] = parc[heapsize];
    downheap(0);
}



int main(void) {
    FILE *fin, *fout;
    fin = fopen("parcare.in", "r");
    fout = fopen("parcare.out", "w");
    
    int n, m, t, i, poz;
    
    scanf("%d%d%d",&n, &m, &t);
        
    for (i=0; i<m; i++) {
        scanf("%d%d", &s[i], &p[i]);
    }
    
    if (n>=m) {
        for (i=0; i<m; i++) {
            printf("%d\n", i+1);
        }
        for (i=0; i<n; i++) {
            if (p[i]>=t) {
                printf("%d ", s[i]);
            } else {
                printf("%d ", -1);
            }
        }
    } else {
        ///facem heapul
        for (i=0; i<n; i++) {
            insert(p[i], i, i+1);
            printf("%d\n", i+1);
        }
        
        for (i=n; i<m; i++) {
            if (s[i]<=heap[0]) {
                printf("%d\n", -1);
            } else {
                printf("%d\n", parc[0]);
                poz = parc[0];
                extractmin();
                insert(p[i], i, poz);
            }
        }
        
        for (i=0; i<n; i++) {
            if (p[idx[i]]>t) {
                printf("%d ", s[idx[i]]);
            } else {
                printf("%d ", -1);
            }
        }
    }
    

    fclose(fin);
    fclose(fout);
    return 0;
}

/*
 3 6 3
 1 3
 4 8
 5 7
 6 9
 10 16
 11 15
 */
 
