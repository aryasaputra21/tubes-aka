#include "matriks.h"
#include <iostream>
#include <fstream>

void buatMatriks(Matriks& M, int n) {
    M.n = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M.data[i][j] = 0;
        }
    }
}

void tambahMatriks(const Matriks& A, const Matriks& B, Matriks& C) {
    C.n = A.n;
    for (int i = 0; i < C.n; i++) {
        for (int j = 0; j < C.n; j++) {
            C.data[i][j] = A.data[i][j] + B.data[i][j];
        }
    }
}

void kurangMatriks(const Matriks& A, const Matriks& B, Matriks& C) {
    C.n = A.n;
    for (int i = 0; i < C.n; i++) {
        for (int j = 0; j < C.n; j++) {
            C.data[i][j] = A.data[i][j] - B.data[i][j];
        }
    }
}

void kaliMatriksIteratif(const Matriks& A, const Matriks& B, Matriks& C) {
    int n = A.n;
    buatMatriks(C, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C.data[i][j] = C.data[i][j] + (A.data[i][k] * B.data[k][j]);
            }
        }
    }
}

void kaliMatriksRekursif(const Matriks& A, const Matriks& B, Matriks& C) {
    int n = A.n;
    C.n = n;

if (n <= 64) {
        kaliMatriksIteratif(A, B, C);
        return;
    }

    int tengah = n / 2;

    Matriks A11, A12, A21, A22;
    Matriks B11, B12, B21, B22;
    A11.n = tengah; A12.n = tengah; A21.n = tengah; A22.n = tengah;
    B11.n = tengah; B12.n = tengah; B21.n = tengah; B22.n = tengah;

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

    Matriks M1, M2, M3, M4, M5, M6, M7;
    Matriks tempA, tempB;
    tempA.n = tengah; tempB.n = tengah;

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A22.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B22.data[i][j];
        }
    }
    kaliMatriksRekursif(tempA, tempB, M1);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] + A22.data[i][j];
        }
    }
    kaliMatriksRekursif(tempA, B11, M2);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B12.data[i][j] - B22.data[i][j];
        }
    }
    kaliMatriksRekursif(A11, tempB, M3);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B21.data[i][j] - B11.data[i][j];
        }
    }
    kaliMatriksRekursif(A22, tempB, M4);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A12.data[i][j];
        }
    }
    kaliMatriksRekursif(tempA, B22, M5);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] - A11.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B12.data[i][j];
        }
    }
    kaliMatriksRekursif(tempA, tempB, M6);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A12.data[i][j] - A22.data[i][j];
            tempB.data[i][j] = B21.data[i][j] + B22.data[i][j];
        }
    }
    kaliMatriksRekursif(tempA, tempB, M7);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            C.data[i][j] = M1.data[i][j] + M4.data[i][j] - M5.data[i][j] + M7.data[i][j];
            C.data[i][j + tengah] = M3.data[i][j] + M5.data[i][j];
            C.data[i + tengah][j] = M2.data[i][j] + M4.data[i][j];
            C.data[i + tengah][j + tengah] = M1.data[i][j] - M2.data[i][j] + M3.data[i][j] + M6.data[i][j];
        }
    }
}

int bacaDataset(string namaFile, Matriks& A, int n) {
    buatMatriks(A, n);
    ifstream file(namaFile);
    if (!file.is_open()) {
        return -1;
    }

    int u, v;
    int jumlahEdge = 0;

    while (file >> u >> v) {
        if (u >= 0 && u < n && v >= 0 && v < n) {
            A.data[u][v] = 1;
            A.data[v][u] = 1;
            jumlahEdge++;
        }
    }

    file.close();
    return jumlahEdge;
}