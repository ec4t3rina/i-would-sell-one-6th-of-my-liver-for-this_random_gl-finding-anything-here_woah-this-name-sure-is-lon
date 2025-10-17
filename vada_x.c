#include <stdio.h>
#include <math.h>

#define HASHMAX 100002
#define NMAX 101
#define STRINGMAX 21

int maxh[HASHMAX];
int fh[HASHMAX];

char nume[NMAX][STRINGMAX];
int lung[NMAX];
int hash[HASHMAX];

int main() {
    int n, i, h, k, found, idx, m, mm;
    char ch;
    
    scanf("%d", &n);
    for (i=0; i<n; i++) {
        ch = fgetc(stdin); /// '\n'
        ch = fgetc(stdin);
        nume[i][lung[i]] = ch;
        lung[i]++;
        h = 0;
        while (ch!=' ') {
            h = (h + 67*ch)%HASHMAX;
            ch = fgetc(stdin);
            nume[i][lung[i]] = ch;
            lung[i]++;
        }
        hash[h] = i;
        scanf("%d", &k);
        maxh[h] = k;
    }
    
    
    scanf("%d", &m);
    ch = fgetc(stdin); /// '\n'
    for (mm=0; mm<m; mm++) {
        ch = fgetc(stdin);
        h = 0;
        while (ch!='\n') {
            h = (h + 67*ch)%HASHMAX;
            ch = fgetc(stdin);
        }
        fh[h]++;
    }
    
    found = 0;
    idx = 0;
    for (i=0; i<HASHMAX; i++) {
        if (maxh[i]!=0) {
            if (maxh[i]>fh[i]) {
                found = 1;
                idx = hash[i];
            }
        }
    }
    
    if (found == 0) {
        printf("NO KPOP FOR VADER");
    } else {
        for (i=0; i<lung[idx]-1; i++) {
            printf("%c", nume[idx][i]);
        }
    }
    
    return 0;
}
