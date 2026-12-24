#ifndef MATRIKS_H
#define MATRIKS_H

#include <string>
using namespace std;

const int MAX = 512;

struct Matriks {
    int data[MAX][MAX];
    int n;
};

void buatMatriks(Matriks& M, int n);
void tambahMatriks(const Matriks& A, const Matriks& B, Matriks& C);
void kurangMatriks(const Matriks& A, const Matriks& B, Matriks& C);

void kaliMatriksIteratif(const Matriks& A, const Matriks& B, Matriks& C, long long& jumlahPerkalian, long long& jumlahTambahKurang);
void kaliMatriksRekursif(const Matriks& A, const Matriks& B, Matriks& C, long long& jumlahPerkalian, long long& jumlahTambahKurang);

int bacaDataset(string namaFile, Matriks& A, int n, int* jumlahDiabaikan = nullptr);

#endif