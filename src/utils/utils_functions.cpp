#include <iostream>
#include "../parameters/parameters.h"
using namespace std;

double *aloc_vectord(int lines)
{
    double *vector;

    vector = new double[lines];
    if (!vector) {
        cout<<"Allocation Error!"<<endl;
        exit(1);
    }
    return vector;
}

individuo *aloc_vectorind(int lines)
{
    individuo *vector;

    vector = new individuo[lines];
    if (!vector) {
        cout<<"Allocation Error!"<<endl;
        exit(1);
    }
    return vector;
}

double **aloc_matrixd(int lines , int collums)
{
    int i;
    double **Matrix;

    Matrix = new double*[lines];
    for (i=0;i<lines;i++) {
        Matrix[i] = new double[collums];
    }
    if (!Matrix) {
        cout<<"Allocation Error!"<<endl;
        exit(1);
    }

    return Matrix;
}

void desaloc_matrixd(double **Matrix , int lines)
{
    int i;

    for(i=0;i<lines;i++) {
        delete [] Matrix[i];
    }
    delete [] Matrix;

}