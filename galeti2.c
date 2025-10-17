#include <stdio.h>

FILE *fin, *fout;

void solve(long long int st, long long int dr, long long int e) {
    if (st<dr) {
        if (e>=(dr-st+1)*2-3) {
            solve(st+1, dr, e-(dr-st+1)+1);
            fprintf(fout, "%lld %lld\n", st+1, st);
        } else {
            solve(st, dr-1, e-1);
            fprintf(fout, "%lld %lld\n", dr, st);
        }
    }
}

int main() {
    fin = fopen("galeti2.in", "r");
    fout = fopen("galeti2.out", "w");
    
    long long int n, e;
    
    fscanf(fin, "%lld%lld", &n, &e);
    
    solve(1, n, e);
    
    fclose(fin);
    fclose(fout);
    return 0;
}
