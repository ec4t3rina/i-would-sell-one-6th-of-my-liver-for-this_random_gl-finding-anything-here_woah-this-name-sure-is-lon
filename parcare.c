#include <stdio.h>
#include <stdlib.h>

#define NMAX 200002

int rez[NMAX];

int heap[NMAX];
int poz[NMAX];

int heapsize;
int pmin;

int comp[NMAX]; //compara cu t


inline int parent(int i) {
    return (i-1)/2;
}
inline int left(int i) {
    return i*2+1;
}
inline int right(int i) {
    return i*2+2;
}

void upheap(int i) {
    int aux;
    while (i>0 && heap[parent(i)]>heap[i]) {
        aux = heap[parent(i)];
        heap[parent(i)] = heap[i];
        heap[i] = aux;
        
        aux = poz[parent(i)];
        poz[parent(i)] = poz[i];
        poz[i] = aux;
        
        i = parent(i);
    }
}

void insert(int val, int pozi) {
    poz[heapsize] = pozi;
    heap[heapsize] = val;
    heapsize++;
    upheap(heapsize-1);
}

void downheap(int i) {
    int st, dr, mini, aux;
    
    mini = i;
    st = left(i);
    dr = right(i);
    
    if (st<heapsize && heap[st]<heap[mini]) {
        mini = st;
    }
    if (dr<heapsize && heap[dr]<heap[mini]) {
        mini = dr;
    }
    
    if (i!=mini) {
        aux = heap[parent(i)];
        heap[parent(i)] = heap[i];
        heap[i] = aux;
        
        aux = poz[parent(i)];
        poz[parent(i)] = poz[i];
        poz[i] = aux;
        
        downheap(mini);
    }
}

void byebye(void) {
    int min;
    
    min = heap[0];
    heapsize--;
    heap[0] = heap[heapsize];
    pmin = poz[0];
    poz[0] = poz[heapsize];
    
    downheap(0);
}

int main(void) {
    ///FILE *fin, *fout;
    ///fin = fopen("parcare.in", "r");
    ///fout = fopen("parcare.out", "w");
    
    int n, m, t, s, p, i;
    
    scanf("%d%d%d", &n, &m, &t);
    
    if (m<=n) {
        for (i=1; i<=m; i++) {
            printf("%d\n", i);
        }
        for (i=1; i<=m; i++) {
            scanf("%d%d", &s, &p);
            if (p<t) {
                printf("%d ", -1);
            } else {
                printf("%d ", i);
            }
        }
    } else {
        for (i=1; i<=n; i++) {
            scanf("%d%d", &s, &p);
            if (p>=t) {
                comp[i] = 1;
            }
            insert(p, i);
            rez[i] = i;
        }
        
        for (i=n+1; i<=m; i++) {
            scanf("%d%d", &s, &p);
            if (s>heap[0]) {
                byebye();
                insert(p, i);
                rez[pmin] = i;
                printf("%d\n", pmin);
            } else {
                printf("%d\n", -1);
            }
        }
        
        for (i=1; i<=n; i++) {
            if (comp[rez[i]]==0) {
                printf("%d ", -1);
            } else {
                printf("%d ", rez[i]);
            }
        }
    }
    
    
    
    //fclose(fin);
    //fclose(fout);
    return 0;
}
