#include <stdio.h>
#include <stdlib.h>

#define MOD 100003

long long int a[3][3];
long long int b[3][3];
long long int og[3][3];

void expomatrix(int exp) {
    int l, c;
    
    a[0][0] = 1;
    a[0][1] = 0;
    a[0][2] = 0;
    a[1][0] = 0;
    a[1][1] = 1;
    a[1][2] = 0;
    a[2][0] = 0;
    a[2][1] = 0;
    a[2][2] = 1;
    while (exp>0) {
        if (exp%2==1) {
            b[0][0] = (a[0][0]*og[0][0] + a[0][1]*og[1][0] + a[0][2]*og[2][0])%MOD;
            b[0][1] = (a[0][0]*og[0][1] + a[0][1]*og[1][1] + a[0][2]*og[2][1])%MOD;
            b[0][2] = (a[0][0]*og[0][2] + a[0][1]*og[1][2] + a[0][2]*og[2][2])%MOD;
            b[1][0] = (a[1][0]*og[0][0] + a[1][1]*og[1][0] + a[1][2]*og[2][0])%MOD;
            b[1][1] = (a[1][0]*og[0][1] + a[1][1]*og[1][1] + a[1][2]*og[2][1])%MOD;
            b[1][2] = (a[1][0]*og[0][2] + a[1][1]*og[1][2] + a[1][2]*og[2][2])%MOD;
            b[2][0] = (a[2][0]*og[0][0] + a[2][1]*og[1][0] + a[2][2]*og[2][0])%MOD;
            b[2][1] = (a[2][0]*og[0][1] + a[2][1]*og[1][1] + a[2][2]*og[2][1])%MOD;
            b[2][2] = (a[2][0]*og[0][2] + a[2][1]*og[1][2] + a[2][2]*og[2][2])%MOD;
            for (l=0; l<3; l++) {
                for (c=0; c<3; c++) {
                    a[l][c] = b[l][c];
                }
            }
        }
        b[0][0] = (og[0][0]*og[0][0] + og[0][1]*og[1][0] + og[0][2]*og[2][0])%MOD;
        b[0][1] = (og[0][0]*og[0][1] + og[0][1]*og[1][1] + og[0][2]*og[2][1])%MOD;
        b[0][2] = (og[0][0]*og[0][2] + og[0][1]*og[1][2] + og[0][2]*og[2][2])%MOD;
        b[1][0] = (og[1][0]*og[0][0] + og[1][1]*og[1][0] + og[1][2]*og[2][0])%MOD;
        b[1][1] = (og[1][0]*og[0][1] + og[1][1]*og[1][1] + og[1][2]*og[2][1])%MOD;
        b[1][2] = (og[1][0]*og[0][2] + og[1][1]*og[1][2] + og[1][2]*og[2][2])%MOD;
        b[2][0] = (og[2][0]*og[0][0] + og[2][1]*og[1][0] + og[2][2]*og[2][0])%MOD;
        b[2][1] = (og[2][0]*og[0][1] + og[2][1]*og[1][1] + og[2][2]*og[2][1])%MOD;
        b[2][2] = (og[2][0]*og[0][2] + og[2][1]*og[1][2] + og[2][2]*og[2][2])%MOD;
        for (l=0; l<3; l++) {
            for (c=0; c<3; c++) {
                og[l][c] = b[l][c];
            }
        }
        exp/=2;
    }
}

long long int expo(long long int b, int k) {
    long long int p;

    p=1;
    while (k>0) {
        if (k%2==1) {
            p = p*b;
            p%=MOD;
        }
        b = b*b;
        b%=MOD;
        k/=2;
    }

    return p;
}

int main() {
    FILE *fin, *fout;
    fin = fopen("2sah.in", "r");
    fout = fopen("2sah.out", "w");
   

    int cer, n, k, i, sum;
    long long int rez;

    fscanf(fin, "%d%d%d", &cer, &n, &k);
    //scanf("%d%d%d", &cer, &n, &k);

    if (cer==1) {
        k--;
        rez = expo(3, k);
        fprintf(fout, "%lld", rez);
        //printf("%lld", rez);
    } else {
        ///transformam k ca sa avem recurenta mai frumoasa
        k = 2*n+2-k;
        
        if (k<n+1) {
            //printf("%d\n", 0);
            fprintf(fout, "0");
        } else if (k==n+1 || k==n+2) {
            //printf("%d\n", 1);
            fprintf(fout, "1");
        } else {
            if (n==1) {
                if (k<=2) {
                    fprintf(fout, "0");
                    //printf("0");
                } else {
                    //printf("1");
                    fprintf(fout, "1");
                }
            } else {
                og[0][0] = 0;
                og[0][1] = 1;
                og[0][2] = 0;
                og[1][0] = 0;
                og[1][1] = 0;
                og[1][2] = 1;
                og[2][0] = 1;
                og[2][1] = 1;
                og[2][2] = 1;
                
                ///transformam k din nou ca sa avem recurenta mai frumoasa
                k-=(n+2);
                
                expomatrix(k);
                
                sum = (a[0][2]+a[1][2]+a[2][2])%MOD;
                
                fprintf(fout, "%d", sum);
                //printf("%d\n", sum);
            }
        }
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
