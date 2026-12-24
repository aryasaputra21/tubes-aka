#include "matriks.h"
#include <iostream>
#include <fstream>
#include <sstream>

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

void kaliMatriksIteratif(const Matriks& A, const Matriks& B, Matriks& C, long long& jumlahPerkalian, long long& jumlahTambahKurang) {
    int n = A.n;

    buatMatriks(C, n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C.data[i][j] = C.data[i][j] +
                    (A.data[i][k] * B.data[k][j]);
                jumlahPerkalian++;
                jumlahTambahKurang++;
            }
        }
    }
}

void kaliMatriksRekursif(const Matriks& A, const Matriks& B, Matriks& C, long long& jumlahPerkalian, long long& jumlahTambahKurang) {
    int n = A.n;

    if (n <= 8) {
        kaliMatriksIteratif(A, B, C, jumlahPerkalian, jumlahTambahKurang);
        return;
    }

    int tengah = n / 2;

    Matriks* pool = new Matriks[17];
    Matriks& A11 = pool[0];
    Matriks& A12 = pool[1];
    Matriks& A21 = pool[2];
    Matriks& A22 = pool[3];
    Matriks& B11 = pool[4];
    Matriks& B12 = pool[5];
    Matriks& B21 = pool[6];
    Matriks& B22 = pool[7];
    Matriks& tempA = pool[8];
    Matriks& tempB = pool[9];
    Matriks& M1 = pool[10];
    Matriks& M2 = pool[11];
    Matriks& M3 = pool[12];
    Matriks& M4 = pool[13];
    Matriks& M5 = pool[14];
    Matriks& M6 = pool[15];
    Matriks& M7 = pool[16];

    A11.n = tengah; A12.n = tengah; A21.n = tengah; A22.n = tengah;
    B11.n = tengah; B12.n = tengah; B21.n = tengah; B22.n = tengah;
    tempA.n = tengah; tempB.n = tengah;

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

    // M1 = (A11 + A22) * (B11 + B22)
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A22.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B22.data[i][j];
            jumlahTambahKurang += 2;
        }
    }
    kaliMatriksRekursif(tempA, tempB, M1, jumlahPerkalian, jumlahTambahKurang);

    // M2 = (A21 + A22) * B11
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] + A22.data[i][j];
            jumlahTambahKurang++;
        }
    }
    kaliMatriksRekursif(tempA, B11, M2, jumlahPerkalian, jumlahTambahKurang);

    // M3 = A11 * (B12 - B22)
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B12.data[i][j] - B22.data[i][j];
            jumlahTambahKurang++;
        }
    }
    kaliMatriksRekursif(A11, tempB, M3, jumlahPerkalian, jumlahTambahKurang);

    // M4 = A22 * (B21 - B11)
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempB.data[i][j] = B21.data[i][j] - B11.data[i][j];
            jumlahTambahKurang++;
        }
    }
    kaliMatriksRekursif(A22, tempB, M4, jumlahPerkalian, jumlahTambahKurang);

    // M5 = (A11 + A12) * B22
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A11.data[i][j] + A12.data[i][j];
            jumlahTambahKurang++;
        }
    }
    kaliMatriksRekursif(tempA, B22, M5, jumlahPerkalian, jumlahTambahKurang);

    // M6 = (A21 - A11) * (B11 + B12)
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A21.data[i][j] - A11.data[i][j];
            tempB.data[i][j] = B11.data[i][j] + B12.data[i][j];
            jumlahTambahKurang += 2;
        }
    }
    kaliMatriksRekursif(tempA, tempB, M6, jumlahPerkalian, jumlahTambahKurang);

    // M7 = (A12 - A22) * (B21 + B22)
    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            tempA.data[i][j] = A12.data[i][j] - A22.data[i][j];
            tempB.data[i][j] = B21.data[i][j] + B22.data[i][j];
            jumlahTambahKurang += 2;
        }
    }
    kaliMatriksRekursif(tempA, tempB, M7, jumlahPerkalian, jumlahTambahKurang);

    C.n = n;

    for (int i = 0; i < tengah; i++) {
        for (int j = 0; j < tengah; j++) {
            C.data[i][j] =
                M1.data[i][j] + M4.data[i][j]
                - M5.data[i][j] + M7.data[i][j];

            C.data[i][j + tengah] =
                M3.data[i][j] + M5.data[i][j];

            C.data[i + tengah][j] =
                M2.data[i][j] + M4.data[i][j];

            C.data[i + tengah][j + tengah] =
                M1.data[i][j] - M2.data[i][j]
                + M3.data[i][j] + M6.data[i][j];

            jumlahTambahKurang += 8;
        }
    }

    delete[] pool;
}

int bacaDataset(string namaFile, Matriks& A, int n, int* jumlahDiabaikan) {
    buatMatriks(A, n);

    if (jumlahDiabaikan != nullptr) {
        *jumlahDiabaikan = 0;
    }

    ifstream file(namaFile);

    if (!file.is_open()) {
        return -1;
    }

    string line;
    int jumlahEdge = 0;

    while (getline(file, line)) {
        if (!line.empty() && static_cast<unsigned char>(line[0]) == 0xEF &&
            line.size() >= 3 && static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }

        istringstream row(line);
        long long u, v;
        string extra;
        if (!(row >> u >> v) || (row >> extra)) {
            if (line.find_first_not_of(" \t\r\n") != string::npos && jumlahDiabaikan != nullptr) {
                ++(*jumlahDiabaikan);
            }
            continue;
        }

        if (u >= 0 && u < n && v >= 0 && v < n) {
            A.data[u][v] = 1;
            A.data[v][u] = 1;
            jumlahEdge++;
        } else if (jumlahDiabaikan != nullptr) {
            ++(*jumlahDiabaikan);
        }
    }

    if (file.bad()) {
        return -1;
    }

    file.close();

    return jumlahEdge;
}