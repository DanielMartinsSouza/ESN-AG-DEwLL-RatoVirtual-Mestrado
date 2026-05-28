#include <cmath>
#include <iostream>
#include "../parameters/parameters.h"
using namespace std;

double *aloc_vectord(int lines) {
    double *vector;

    vector = new double[lines];
    if (!vector) {
        cout << "Allocation Error!" << endl;
        exit(1);
    }
    return vector;
}

individuo *aloc_vectorind(int lines) {
    individuo *vector;

    vector = new individuo[lines];
    if (!vector) {
        cout << "Allocation Error!" << endl;
        exit(1);
    }
    return vector;
}

double **aloc_matrixd(int lines, int collums) {
    int i;
    double **Matrix;

    Matrix = new double *[lines];
    for (i = 0; i < lines; i++) {
        Matrix[i] = new double[collums];
    }
    if (!Matrix) {
        cout << "Allocation Error!" << endl;
        exit(1);
    }

    return Matrix;
}

void desaloc_matrixd(double **Matrix, int lines) {
    int i;

    for (i = 0; i < lines; i++) {
        delete [] Matrix[i];
    }
    delete [] Matrix;
}

double random_dou(void) {
    return (rand() / double(RAND_MAX)); //  random double in [0.0, 1.0]:
}

double normEuc(double *x, int l) {
    double norm = 0.0;
    int i;

    for (i = 0; i < l; i++)
        norm += x[i] * x[i];

    return (sqrt(norm));
}

void multMatrixVect(double *y, double **A, int l_A, int c_A, double *x, int l_x) {
    int i, j;

    if (c_A != l_x) {
        cout << "Error - multiplication: size of matrix or vector!" << endl;
        exit(1);
    }

    for (i = 0; i < l_A; i++) {
        y[i] = 0.0;
        for (j = 0; j < c_A; j++) {
            y[i] = y[i] + A[i][j] * x[j];
        }
    }
}

double largEig(double **M, int l, int c) {
    int i, k = 0;
    double temp, b;
    double *x = aloc_vectord(c);
    double *y = aloc_vectord(c);

    for (i = 0; i < c; i++) x[i] = 1.0;
    b = normEuc(x, c);

    do {
        multMatrixVect(y, M, l, c, x, c);
        temp = b;
        b = normEuc(y, c);

        // PROTEÇÃO: Se a norma sumiu, a matriz não tem raio espectral > 0
        if (b < 1e-10) {
            delete[] y;
            delete[] x;
            return 0.0;
        }

        for (i = 0; i < c; i++) x[i] = y[i] / b;

        k++;
        if (k > 1000) break; // Proteção contra oscilação infinita
    } while (fabs(b - temp) > 0.0001);

    delete[] y;
    delete[] x;
    return b > 0.0001 ? b : 0.0001;
}

int random_int(int L_range, int H_range) {
    return ((int) ((rand() / (RAND_MAX + 1.0)) * (H_range - L_range + 1) + L_range));
    // random integer beteween [L_range and H_range]
}

int *aloc_vectori(int lines) {
    int *vector;

    vector = new int[lines];
    if (!vector) {
        cout << "Allocation Error!" << endl;
        exit(1);
    }
    return vector;
}

int **aloc_matrixi(int lines, int collums) {
    int i, **Matrix;

    Matrix = new int *[lines];
    for (i = 0; i < lines; i++) {
        Matrix[i] = new int[collums];
    }
    if (!Matrix) {
        cout << "Allocation Error!" << endl;
        exit(1);
    }

    return Matrix;
}

void desaloc_matrixi(int **Matrix, int lines) {
    int i;

    for (i = 0; i < lines; i++) {
        delete [] Matrix[i];
    }
    delete [] Matrix;
}

void rand_perm_size(int *inp, int *out, int size_inp, int size_out) {
    int j, aux, *auxv;

    auxv = aloc_vectori(size_inp);

    for (int i = 0; i < size_inp; i++)
        auxv[i] = inp[i];

    for (int i = 0; i < size_out; i++) {
        j = random_int(i, size_inp - 1);
        aux = auxv[i];
        auxv[i] = auxv[j];
        auxv[j] = aux;
        out[i] = auxv[i];
    }

    delete [] auxv;
}
