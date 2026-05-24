#ifndef ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#define ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#include <iostream>
using namespace std;

typedef double alelo; // tipo de dado que os alelos podem assumir

typedef struct {
    alelo *cromossomo; // cromossomo
    double fitness; // funcao de avaliacao
    int pai1, pai2; // indice dos pais
} individuo;

typedef struct {
    individuo *indiv;
    double somaFitness;
    double mediaFitness;
    double maxFitness;
    int melhorIndividuo;
    int melhorIndividuo2;
} populacao;

// Variaveis Globais
extern populacao popVelha, popNova;

// Metodos e Variaveis do AG
void run_GA();

extern int nroMaxExec; // numero de repeticoes do AG
extern int tamPop, lcrom, maxGen;

// Metodos e Variaveis da ESN
extern int reservoir_size, n_out; //Parametros ESN

// Simulação Parametros
extern double *bestX, *bestY, *pX, *pY;
extern int nsteps;

// Variaveis para salvar os dados
extern double *arq_media_fitness, *arq_melhor_fitness; // dados para serem gravados
extern double **arq_melhor_individuo; // dados para serem gravados

// utils functions
double *aloc_vectord(int lines);

individuo *aloc_vectorind(int lines);

double **aloc_matrixd(int lines, int collums);

void desaloc_matrixd(double **Matrix, int lines);

#endif //ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
