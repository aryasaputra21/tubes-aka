#include "matriks.h"
#include <iostream>

Matriks buatMatriks(int n) {
    Matriks A;
    A.n = n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A.data[i][j] = 0;
        }
    }

    return A;
}


Matriks tambahMatriks(Matriks A, Matriks B) {
    Matriks C;
    C.n = A.n;

    for (int i = 0; i < C.n; i++) {
        for (int j = 0; j < C.n; j++) {
            C.data[i][j] = A.data[i][j] + B.data[i][j];
        }
    }

    return C;
}

Matriks kurangMatriks(Matriks A, Matriks B) {
    Matriks C;
    C.n = A.n;

    for (int i = 0; i < C.n; i++) {
        for (int j = 0; j < C.n; j++) {
            C.data[i][j] = A.data[i][j] - B.data[i][j];
        }
    }

    return C;
}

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
