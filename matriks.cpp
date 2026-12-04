#include "matriks.h"
#include <iostream>

Matriks tambahMatriks(Matriks A, Matriks B){}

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

}

Matriks kaliMatriksRekursif(Matriks A, Matriks B) {
    
}