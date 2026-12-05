#include "matriks.h"
#include <iostream>

Matriks tambahMatriks(Matriks A, Matriks B){}

Matriks buatMatriks(int n) {
    Matriks M;
    M.n = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M.data[i][j] = 0;
        }
    }
    return M;
}

Matriks kaliMatriksIteratif(Matriks A, Matriks B) {
int n = A.n;
    Matriks C = buatMatriks(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C.data[i][j] = C.data[i][j] + (A.data[i][k] * B.data[k][j]);
            }
        }
    }
    return C;
}

Matriks kaliMatriksRekursif(Matriks A, Matriks B) {
    
}