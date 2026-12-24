#include <iomanip>
#include <iostream>
#include <string>

#include "matriks.h"

using namespace std;

void tampilCuplikanMatriks(const Matriks& M) {
    const int batas = M.n < 16 ? M.n : 16;

    for (int i = 0; i < batas; i++) {
        for (int j = 0; j < batas; j++) {
            cout << M.data[i][j] << (j + 1 == batas ? "" : "\t");
        }
        cout << endl;
    }
}

static bool ukuranDidukung(int n) {
    return n >= 1 && n <= MAX && (n & (n - 1)) == 0;
}

static bool parseUkuran(const char* teks, int& n) {
    try {
        size_t parsed = 0;
        n = stoi(teks, &parsed);
        return parsed == string(teks).size();
    } catch (...) {
        return false;
    }
}

static void cetakMatriksJson(const Matriks& M) {
    cout << '[';
    for (int i = 0; i < M.n; ++i) {
        if (i) cout << ',';
        cout << '[';
        for (int j = 0; j < M.n; ++j) {
            if (j) cout << ',';
            cout << M.data[i][j];
        }
        cout << ']';
    }
    cout << ']';
}

static int jalankanJson(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Penggunaan: main.exe --json <ukuran> <path-dataset>" << endl;
        return 2;
    }

    int n = 0;
    if (!parseUkuran(argv[2], n)) {
        cerr << "Ukuran matriks harus berupa bilangan bulat." << endl;
        return 2;
    }

    if (!ukuranDidukung(n)) {
        cerr << "Ukuran matriks harus pangkat dua antara 1 sampai " << MAX << "." << endl;
        return 2;
    }

    static Matriks A;
    static Matriks iterative;
    static Matriks strassen;
    int ignoredRows = 0;

    const int validRows = bacaDataset(argv[3], A, n, &ignoredRows);

    if (validRows == -1) {
        cerr << "Gagal membuka atau membaca file dataset." << endl;
        return 3;
    }

    long long mulIteratif = 0;
    long long addIteratif = 0;
    kaliMatriksIteratif(A, A, iterative, mulIteratif, addIteratif);

    long long mulStrassen = 0;
    long long addStrassen = 0;
    kaliMatriksRekursif(A, A, strassen, mulStrassen, addStrassen);

    const long long totalIteratif = mulIteratif + addIteratif;
    const long long totalStrassen = mulStrassen + addStrassen;
    const long long selisihOperasi = totalIteratif > totalStrassen
        ? totalIteratif - totalStrassen
        : totalStrassen - totalIteratif;

    bool equal = true;
    for (int i = 0; i < n && equal; ++i) {
        for (int j = 0; j < n; ++j) {
            if (iterative.data[i][j] != strassen.data[i][j]) {
                equal = false;
                break;
            }
        }
    }

    string fewer = "tied";
    if (totalIteratif < totalStrassen) {
        fewer = "iterative";
    } else if (totalStrassen < totalIteratif) {
        fewer = "strassen";
    }

    cout << setprecision(12)
         << "{\"status\":\"ok\",\"size\":" << n
         << ",\"validEdges\":" << validRows
         << ",\"ignoredRows\":" << ignoredRows
         << ",\"operations\":{\"iterative\":{\"multiplications\":" << mulIteratif
         << ",\"addSub\":" << addIteratif
         << ",\"total\":" << totalIteratif
         << "},\"strassen\":{\"multiplications\":" << mulStrassen
         << ",\"addSub\":" << addStrassen
         << ",\"total\":" << totalStrassen << "}}"
         << ",\"operationDifference\":" << selisihOperasi
         << ",\"fewerOperations\":\"" << fewer << "\",\"percentDifference\":";

    const long long maxTotal = totalIteratif > totalStrassen ? totalIteratif : totalStrassen;
    if (maxTotal == 0) {
        cout << "null";
    } else {
        cout << ((double)selisihOperasi / (double)maxTotal * 100.0);
    }

    cout << ",\"matricesEqual\":" << (equal ? "true" : "false")
         << ",\"results\":{\"iterative\":";

    cetakMatriksJson(iterative);

    cout << ",\"strassen\":";

    cetakMatriksJson(strassen);

    cout << "}}" << endl;

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--json") {
        return jalankanJson(argc, argv);
    }

    int n = 512;
    string namaFile = "dataset.txt";

    if (argc >= 2) {
        if (!parseUkuran(argv[1], n)) {
            cerr << "Ukuran matriks harus berupa bilangan bulat." << endl;
            return 2;
        }
    }

    if (argc >= 3) namaFile = argv[2];

    if (!ukuranDidukung(n)) {
        cerr << "Ukuran matriks harus pangkat dua antara 1 sampai " << MAX << "." << endl;
        return 2;
    }

    static Matriks A;
    static Matriks hasilIteratif;
    static Matriks hasilRekursif;
    int ignoredRows = 0;

    const int jumlahEdge = bacaDataset(namaFile, A, n, &ignoredRows);

    if (jumlahEdge == -1) {
        cerr << "Error: Gagal membuka file dataset (" << namaFile << ")." << endl;
        return 1;
    }

    long long mulIteratif = 0;
    long long addIteratif = 0;
    kaliMatriksIteratif(A, A, hasilIteratif, mulIteratif, addIteratif);

    long long mulStrassen = 0;
    long long addStrassen = 0;
    kaliMatriksRekursif(A, A, hasilRekursif, mulStrassen, addStrassen);

    const long long totalIteratif = mulIteratif + addIteratif;
    const long long totalStrassen = mulStrassen + addStrassen;
    const long long selisihOperasi = totalIteratif > totalStrassen
        ? totalIteratif - totalStrassen
        : totalStrassen - totalIteratif;

    bool hasilSama = true;
    for (int i = 0; i < n && hasilSama; ++i) {
        for (int j = 0; j < n; ++j) {
            if (hasilIteratif.data[i][j] != hasilRekursif.data[i][j]) {
                hasilSama = false;
                break;
            }
        }
    }

    cout << "Total Edge Terbaca      : " << jumlahEdge << " baris relasi" << endl
         << "Relasi Diabaikan        : " << ignoredRows << " baris" << endl
         << "Ukuran Matriks (N)      : " << n << " x " << n << endl
         << "Perkalian Iteratif      : " << mulIteratif << " operasi" << endl
         << "Tambah/Kurang Iteratif  : " << addIteratif << " operasi" << endl
         << "Total Operasi Iteratif  : " << totalIteratif << " operasi" << endl
         << "Perkalian Strassen      : " << mulStrassen << " operasi" << endl
         << "Tambah/Kurang Strassen  : " << addStrassen << " operasi" << endl
         << "Total Operasi Strassen  : " << totalStrassen << " operasi" << endl
         << "Selisih Total Operasi   : " << selisihOperasi << " operasi" << endl
         << "Hasil kedua algoritma   : " << (hasilSama ? "sama" : "berbeda") << endl
         << endl << "Cuplikan Matriks Hasil A x A (maksimal 16x16):" << endl;

    tampilCuplikanMatriks(hasilRekursif);

    return 0;
}