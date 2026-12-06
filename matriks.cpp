#include "matriks.h"
#include <iostream>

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
    int n = A.n;

    if (n == 1) {
        Matriks C = buatMatriks(1);
        C.data[0][0] = A.data[0][0] * B.data[0][0];
        return C;
    }

    int tengah = n / 2;

    Matriks A11 = buatMatriks(tengah);
    Matriks A12 = buatMatriks(tengah);
    Matriks A21 = buatMatriks(tengah);
    Matriks A22 = buatMatriks(tengah);

    Matriks B11 = buatMatriks(tengah);
    Matriks B12 = buatMatriks(tengah);
    Matriks B21 = buatMatriks(tengah);
    Matriks B22 = buatMatriks(tengah);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            A11.data[i][j] = A.data[i][j];
            A12.data[i][j] = A.data[i][j + tengah];
            A21.data[i][j] = A.data[i + tengah][j];
            A22.data[i][j] = A.data[i + tengah][j + tengah];

            B11.data[i][j] = B.data[i][j];
            B12.data[i][j] = B.data[i][j + tengah];
            B21.data[i][j] = B.data[i + tengah][j];
            B22.data[i][j] = B.data[i + tengah][j + tengah];
        }
    }

    Matriks tempA = buatMatriks(tengah);
    Matriks tempB = buatMatriks(tengah);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A22.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B22.data[i][j];
        }
    }
    Matriks M1 = kaliMatriksRekursif(tempA, tempB);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] + A22.data[i][j];
        }
    }
    Matriks M2 = kaliMatriksRekursif(tempA, B11);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B12.data[i][j] - B22.data[i][j];
        }
    }
    Matriks M3 = kaliMatriksRekursif(A11, tempB);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B21.data[i][j] - B11.data[i][j];
        }
    }
    Matriks M4 = kaliMatriksRekursif(A22, tempB);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A12.data[i][j];
        }
    }
    Matriks M5 = kaliMatriksRekursif(tempA, B22);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] - A11.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B12.data[i][j];
        }
    }
    Matriks M6 = kaliMatriksRekursif(tempA, tempB);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A12.data[i][j] - A22.data[i][j];
            tempB.data[i][j] = B21.data[i][j] + B22.data[i][j];
        }
    }
    Matriks M7 = kaliMatriksRekursif(tempA, tempB);

    Matriks C = buatMatriks(n);
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            C.data[i][j] = M1.data[i][j] + M4.data[i][j] - M5.data[i][j] + M7.data[i][j];
            C.data[i][j + tengah] = M3.data[i][j] + M5.data[i][j];
            C.data[i + tengah][j] = M2.data[i][j] + M4.data[i][j];
            C.data[i + tengah][j + tengah] = M1.data[i][j] - M2.data[i][j] + M3.data[i][j] + M6.data[i][j];
        }
    }
    return C;
}