#include "matriks.h"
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

void kaliMatriksRekursif(const Matriks& A, const Matriks& B, Matriks& C, int level) {
    int n = A.n;
    C.n = n;

    if (n == 1) {
        C.data[0][0] = A.data[0][0] * B.data[0][0];
        return;
    }
    if (level >= MAX_LEVEL) {
        return;
    }

    int tengah = n / 2;

    static Matriks A11[MAX_LEVEL], A12[MAX_LEVEL], A21[MAX_LEVEL], A22[MAX_LEVEL];
    static Matriks B11[MAX_LEVEL], B12[MAX_LEVEL], B21[MAX_LEVEL], B22[MAX_LEVEL];
    static Matriks M1[MAX_LEVEL], M2[MAX_LEVEL], M3[MAX_LEVEL], M4[MAX_LEVEL];
    static Matriks M5[MAX_LEVEL], M6[MAX_LEVEL], M7[MAX_LEVEL];
    static Matriks tempA[MAX_LEVEL], tempB[MAX_LEVEL];

    A11[level].n = tengah; A12[level].n = tengah;
    A21[level].n = tengah; A22[level].n = tengah;
    B11[level].n = tengah; B12[level].n = tengah;
    B21[level].n = tengah; B22[level].n = tengah;

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            A11[level].data[i][j] = A.data[i][j];
            A12[level].data[i][j] = A.data[i][j + tengah];
            A21[level].data[i][j] = A.data[i + tengah][j];
            A22[level].data[i][j] = A.data[i + tengah][j + tengah];

            B11[level].data[i][j] = B.data[i][j];
            B12[level].data[i][j] = B.data[i][j + tengah];
            B21[level].data[i][j] = B.data[i + tengah][j];
            B22[level].data[i][j] = B.data[i + tengah][j + tengah];
        }
    }

    // M1 = (A11 + A22) * (B11 + B22)
    tambahMatriks(A11[level], A22[level], tempA[level]);
    tambahMatriks(B11[level], B22[level], tempB[level]);
    kaliMatriksRekursif(tempA[level], tempB[level], M1[level], level + 1);

    // M2 = (A21 + A22) * B11
    tambahMatriks(A21[level], A22[level], tempA[level]);
    kaliMatriksRekursif(tempA[level], B11[level], M2[level], level + 1);

    // M3 = A11 * (B12 - B22)
    kurangMatriks(B12[level], B22[level], tempB[level]);
    kaliMatriksRekursif(A11[level], tempB[level], M3[level], level + 1);

    // M4 = A22 * (B21 - B11)
    kurangMatriks(B21[level], B11[level], tempB[level]);
    kaliMatriksRekursif(A22[level], tempB[level], M4[level], level + 1);

    // M5 = (A11 + A12) * B22
    tambahMatriks(A11[level], A12[level], tempA[level]);
    kaliMatriksRekursif(tempA[level], B22[level], M5[level], level + 1);

    // M6 = (A21 - A11) * (B11 + B12)
    kurangMatriks(A21[level], A11[level], tempA[level]);
    tambahMatriks(B11[level], B12[level], tempB[level]);
    kaliMatriksRekursif(tempA[level], tempB[level], M6[level], level + 1);

    // M7 = (A12 - A22) * (B21 + B22)
    kurangMatriks(A12[level], A22[level], tempA[level]);
    tambahMatriks(B21[level], B22[level], tempB[level]);
    kaliMatriksRekursif(tempA[level], tempB[level], M7[level], level + 1);

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            C.data[i][j] = M1[level].data[i][j] + M4[level].data[i][j]
                         - M5[level].data[i][j] + M7[level].data[i][j];
            C.data[i][j + tengah] = M3[level].data[i][j] + M5[level].data[i][j];
            C.data[i + tengah][j] = M2[level].data[i][j] + M4[level].data[i][j];
            C.data[i + tengah][j + tengah] = M1[level].data[i][j] - M2[level].data[i][j]
                                           + M3[level].data[i][j] + M6[level].data[i][j];
        }
    }
}

int bacaDataset(string namaFile, Matriks& A, int n, int& jumlahDiabaikan) {
    buatMatriks(A, n);
    jumlahDiabaikan = 0;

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
            jumlahEdge = jumlahEdge + 1;
        } else {
            jumlahDiabaikan = jumlahDiabaikan + 1;
        }
    }

    file.close();
    return jumlahEdge;
}