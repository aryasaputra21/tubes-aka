#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include "matriks.h"

using namespace std;

void tampilCuplikanMatriks(const Matriks& M) {
    int batas = M.n < 16 ? M.n : 16;

    for (int i = 0; i < batas; i++) {
        for (int j = 0; j < batas; j++) {
            cout << M.data[i][j] << (j + 1 == batas ? "" : "\t");
        }
        cout << endl;
    }
}

int ubahKeAngka(string teks) {
    if (teks.empty()) {
        return -1;
    }

    int hasil = 0;
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] < '0' || teks[i] > '9') {
            return -1;
        }
        hasil = hasil * 10 + (teks[i] - '0');
        if (hasil > MAX) {
            return -1;
        }
    }
    return hasil;
}

bool cekPangkatDua(int n) {
    if (n < 1 || n > MAX) {
        return false;
    }
    while (n % 2 == 0) {
        n = n / 2;
    }
    return n == 1;
}

bool cekMatriksSama(const Matriks& A, const Matriks& B, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (A.data[i][j] != B.data[i][j]) {
                return false;
            }
        }
    }
    return true;
}

int main(int argc, char* argv[]) {
    int n = 64;
    string namaFile = "dataset.txt";

    if (argc >= 2) {
        n = ubahKeAngka(argv[1]);
    }
    if (argc >= 3) {
        namaFile = argv[2];
    }

    if (!cekPangkatDua(n)) {
        cout << "Error: Ukuran matriks harus pangkat 2 (1 sampai " << MAX << ")." << endl;
        return 1;
    }

    static Matriks A;
    static Matriks hasilIteratif;
    static Matriks hasilRekursif;
    int jumlahDiabaikan = 0;

    int jumlahEdge = bacaDataset(namaFile, A, n, jumlahDiabaikan);
    if (jumlahEdge == -1) {
        cout << "Error: Gagal membuka file dataset (" << namaFile << ")." << endl;
        return 1;
    }

    clock_t mulaiIteratif = clock();
    kaliMatriksIteratif(A, A, hasilIteratif);
    clock_t selesaiIteratif = clock();
    double durasiIteratif = (double)(selesaiIteratif - mulaiIteratif) * 1000.0 / CLOCKS_PER_SEC;

    clock_t mulaiRekursif = clock();
    kaliMatriksRekursif(A, A, hasilRekursif);
    clock_t selesaiRekursif = clock();
    double durasiRekursif = (double)(selesaiRekursif - mulaiRekursif) * 1000.0 / CLOCKS_PER_SEC;

    double selisih = durasiIteratif - durasiRekursif;
    if (selisih < 0) {
        selisih = selisih * -1;
    }

    bool sama = cekMatriksSama(hasilIteratif, hasilRekursif, n);

    cout << fixed << setprecision(4);
    cout << "Total Edge Terbaca   : " << jumlahEdge << " baris relasi" << endl;
    cout << "Relasi Diabaikan     : " << jumlahDiabaikan << " baris" << endl;
    cout << "Ukuran Matriks (N)   : " << n << " x " << n << endl;
    cout << "Waktu Iteratif O(n^3): " << durasiIteratif << " ms" << endl;
    cout << "Waktu Strassen       : " << durasiRekursif << " ms" << endl;
    cout << "Perbandingan         : ";

    if (durasiRekursif < durasiIteratif) {
        cout << "Strassen lebih cepat " << selisih << " ms" << endl;
    } else if (durasiIteratif < durasiRekursif) {
        cout << "Iteratif lebih cepat " << selisih << " ms" << endl;
    } else {
        cout << "Seri (waktu sama)" << endl;
    }

    cout << "Hasil kedua algoritma: " << (sama ? "sama" : "berbeda") << endl;
    cout << endl;
    cout << "Cuplikan Matriks Hasil A x A (maksimal 16x16):" << endl;
    tampilCuplikanMatriks(hasilRekursif);

    return 0;
}