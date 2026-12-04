#ifndef MATRIKS_H
#define MATRIKS_H

#include <string>
using namespace std;

const int MAX = 64;

struct Matriks {
    int data[MAX][MAX];
    int n;
};

Matriks buatMatriks(int n);
Matriks tambahMatriks(Matriks A, Matriks B);
Matriks kurangMatriks(Matriks A, Matriks B);
Matriks kaliMatriksIteratif(Matriks A, Matriks B);
Matriks kaliMatriksRekursif(Matriks A, Matriks B);
Matriks bacaDataset(string namaFile, int n);

#endif