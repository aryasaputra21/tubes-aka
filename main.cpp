#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include "matriks.h"

using namespace std;

void tampilCuplikanMatriks(const Matriks& M) {
    int batas = 16;
    if (M.n < 16) {
        batas = M.n;
    }

    for (int i = 0; i < batas; i++) {
        for (int j = 0; j < batas; j++) {
            cout << M.data[i][j] << "\t";
        }
        cout << endl;
    }
}

int main(int argc, char* argv[]) {
    int n = 4096;
    string namaFile = "dataset.txt";

    if (argc >= 2) {
        n = stoi(argv[1]);
    }
    if (argc >= 3) {
        namaFile = argv[2];
    }

    if (n > MAX) {
        n = MAX;
    }

    static Matriks A;
    static Matriks hasilIteratif;
    static Matriks hasilRekursif;

    int jumlahEdge = bacaDataset(namaFile, A, n);
    if (jumlahEdge == -1) {
        cout << "Error: Gagal membuka file dataset (" << namaFile << ")." << endl;
        return 1;
    }

    auto mulaiIteratif = chrono::high_resolution_clock::now();
    kaliMatriksIteratif(A, A, hasilIteratif);
    auto selesaiIteratif = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> durasiIteratif = selesaiIteratif - mulaiIteratif;

    auto mulaiRekursif = chrono::high_resolution_clock::now();
    kaliMatriksRekursif(A, A, hasilRekursif);
    auto selesaiRekursif = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> durasiRekursif = selesaiRekursif - mulaiRekursif;

    cout << fixed << setprecision(4);
    cout << "Total Edge Terbaca   : " << jumlahEdge << " pasang relasi" << endl;
    cout << "Ukuran Matriks (N)   : " << n << " x " << n << endl;
    cout << "Waktu Iteratif O(n^3): " << durasiIteratif.count() << " ms" << endl;
    cout << "Waktu Strassen       : " << durasiRekursif.count() << " ms" << endl;

    double selisih = durasiIteratif.count() - durasiRekursif.count();
    if (selisih < 0) {
        selisih = selisih * -1;
    }

    if (durasiRekursif.count() < durasiIteratif.count()) {
        cout << "Perbandingan         : Strassen lebih cepat " << selisih << " ms" << endl;
    } else {
        cout << "Perbandingan         : Iteratif lebih cepat " << selisih << " ms" << endl;
    }

    cout << endl;
    cout << "Cuplikan Matriks Hasil A x A (16x16 sudut kiri atas):" << endl;
    tampilCuplikanMatriks(hasilRekursif);

    return 0;
}