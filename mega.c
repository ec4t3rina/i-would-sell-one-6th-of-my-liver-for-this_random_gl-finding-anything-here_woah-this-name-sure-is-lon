#include <stdio.h>
#include <math.h>

#define MMAX 200002

long long int heap[MMAX];
int heapsize;

static inline int parent(int i) {
    return (i-1)/2;
}
static inline int stanga(int i) {
    return i*2 + 1;
}
static inline int dreapta(int i) {
    return i*2 + 2;
}

void upheap(int i) {
    long long int aux;
    while (i>0 && heap[parent(i)] > heap[i]) {
        aux = heap[parent(i)];
        heap[parent(i)] = heap[i];
        heap[i] = aux;
        i = parent(i);
    }
}

void addval(long long int x) {
    heap[heapsize] = x;
    heapsize++;
    upheap(heapsize-1);
}

void downheap(int i) {
    int st, dr, minim;
    long long int aux;

    minim = i;
    st = stanga(i);
    dr = dreapta(i);
    
    if (st<heapsize && heap[st]<heap[minim]) {
        minim = st;
    }
    if (dr<heapsize && heap[dr]<heap[minim]) {
        minim = dr;
    }

    if (i!=minim) {
        aux = heap[i];
        heap[i] = heap[minim];
        heap[minim] = aux;
        downheap(minim);
    }
}

long long int delmin() {
    long long int mini;
    
    mini = heap[0];
    heapsize--;
    heap[0] = heap[heapsize];
    downheap(0);

    return mini;
}

int main() {
    int n, m, i;
    long long int timp, k, t;
    
    
    scanf("%d%d", &m, &n);
    
    if (m>n) {
        printf("%d\n", 0);
    } else {
        timp = 0;
        
        for (i=0; i<m; i++) {
            scanf("%lld", &k);
            addval(k);
        }
        
        for (i=m; i<n; i++) {
            scanf("%lld", &k);
            t = delmin();
            k+=t;
            addval(k);
        }
        t = delmin();
        timp+=t;
        
        printf("%lld\n", timp);
    }
    
    
    return 0;
}
