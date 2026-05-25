#ifndef ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#define ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#include <iostream>
#include "../core/ESN.h"
#include "../core/Random.h"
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
extern Random *random2;
extern double beta;

// Fitness
double calcFitness(alelo *indiv);

// Metodos e Variaveis do AG
void ga_run();
void ga_estatistica(populacao *pop, int gen);
void ga_geracao(int gen);
int ga_selecao(populacao *pop, int j);
void ga_crossover(alelo *pai1, alelo *pai2, alelo *filho1 , alelo *filho2 ,  int j );
extern double taxaCross , taxaMut; // taxas de crossover e mutacao
extern bool elitismo; // true: elitismo ; false: sem elitismo
extern int tamTorneio; // tamanho do torneio (usado na selecao por torneio)
extern int nroMaxExec; // numero de repeticoes do AG
extern int tamPop, lcrom, maxGen;

// Metodos e Variaveis da ESN
extern ESN *esn;
extern int input_size, reservoir_size, n_out, n_stab, n_examples; //Parametros ESN
extern double spectral_radius_d, sparsity;

// Simulação Parametros
extern double *bestX, *bestY, *pX, *pY, bestFitness, *bestAcoes;
extern int st_pos, nsteps, nForward, nRot45, nRot90, nRotInv45, gDireto, gProbMem, pBeta;
extern double **reservoir_activations_steps; // Ativações do reservatório
extern double **output_activations_steps; // Ativações da saída
extern double **best_reservoir_activations_steps; // Melhor ativação do reservatório por passos
extern double **best_output_activations_steps; // Melhor ativação da saída por passos

// Variaveis para salvar os dados
extern double *arq_media_fitness, *arq_melhor_fitness; // dados para serem gravados
extern double **arq_melhor_individuo; // dados para serem gravados

// utils functions
double *aloc_vectord(int lines);

individuo *aloc_vectorind(int lines);

double **aloc_matrixd(int lines, int collums);

void desaloc_matrixd(double **Matrix, int lines);

double random_dou(void);

void multMatrixVect(double *y, double **A, int l_A, int c_A, double *x, int l_x);

double largEig(double **M, int l, int c);

int random_int(int L_range, int H_range);

// files
void apaga_arquivos(int nroExec);

void arq_saida(int nroExec);

void salv_pop(int nroExec);

#endif //ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
