#ifndef ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#define ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
#include <iostream>
#include "../core/ESN.h"
#include "../core/Random.h"
#include "../core/estVIG2.h"
#define EPS2 1.0e-8		// used to compare solution elements
#define EPS4 1.0e-3		// used to compare fitness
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
extern string dirGlobal;

// Fitness
double calcFitness(alelo *indiv);

// Metodos e Variaveis dos algoritmos evolucionarios
//GA
void ga_run();

void ga_estatistica(populacao *pop, int gen);

void ga_geracao(int gen);

int ga_selecao(populacao *pop, int j);

void ga_crossover(alelo *pai1, alelo *pai2, alelo *filho1, alelo *filho2, int j);

extern double taxaCross, taxaMut; // taxas de crossover e mutacao
extern bool elitismo; // true: elitismo ; false: sem elitismo
extern int tamTorneio; // tamanho do torneio (usado na selecao por torneio)
extern int nroMaxExec; // numero de repeticoes do AG
extern int tamPop, lcrom, maxGen;
extern int ag_crossover_type; // crossover type: 1 - um ponto; 2 - dois pontos; 3 - uniforme
//DE
void dewll_run();

void dewll_estatistica(populacao *pop, int n_run, int n_edges_eVIG);

void dewll_geracao(int n_run, estVIG2 *eVIG_instance);

void dewll_mutation(alelo *offspring, int j);

void dewll_crossover(alelo *parent1, alelo *parent2, alelo *offspring, estVIG2 *eVIG_instance, double pdyn);

double LinkageLearning(alelo *x, alelo *parent, estVIG2 *eVIG_instance, double fx);

extern double **Madj_m; // Mean Adjacency Matrix (2-variable interaction)
extern double *weightVert_m; // Mean variable importance vector
extern int *vsort_aux; // auxiliar sorted vector of integers (used in different methods)
extern int LL_flag; // linkage learning flag (0-without LL; 1-with online LL; 2-with offline LL)
extern int stop_cr; // stop_criterion: 0-time; 1-nfeval
extern int stop_flag; // stop flag
extern long int nfeval; // number of fitness evaluations
extern double CR_DE; // crossover probability: DE parameter CR
extern int de_crossover_type; // crossover type: 1 - Binomial Crossover; 2 - VIntX; 3 - GbinX
extern int mutation_type; // mutation type: 1 - DE/rand/1; 2 - DE/best/1
extern long int max_nfeval; // maximum nfeval for experiments with maximum number of fitness evaluations
extern double pLL; // probability of testing LL in an offspring
extern double F_DE; // differential weight: DE parameter F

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
extern double **File_best_ind; // data to be stored: best individual
extern double *file_n_edges_eVIG; // data to be stored: number of edges of the eVIG
extern double *file_best_fitness; // data to be stored: best fitness

// utils functions
double *aloc_vectord(int lines);

individuo *aloc_vectorind(int lines);

double **aloc_matrixd(int lines, int collums);

void desaloc_matrixd(double **Matrix, int lines);

double random_dou(void);

void multMatrixVect(double *y, double **A, int l_A, int c_A, double *x, int l_x);

double largEig(double **M, int l, int c);

int random_int(int L_range, int H_range);

int *aloc_vectori(int lines);

int **aloc_matrixi(int lines, int collums);

void desaloc_matrixi(int **Matrix, int lines);

void rand_perm_size(int *inp, int *out, int size_inp, int size_out);

// files
void apaga_arquivos(int nroExec);

void arq_saida(int nroExec);

void salv_pop(int nroExec);

void file_output(int total_runs, string dirDE);

void simulacao_salv_dados(int seed, int nroExec, string dirFile);

#endif //ESN_AG_DEWLL_RATOVIRTUAL_PARAMETERS_H
