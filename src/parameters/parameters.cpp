#include "parameters.h"

// Metodos e Variaveis da ESN
ESN *esn;
int input_size = 6;
int reservoir_size = 10;
int n_out = 4;
double spectral_radius_d = 0.95;
double sparsity = 0.1;
int n_stab = 10;
int n_examples = 10;

// Variaveis Globais
populacao popVelha, popNova;
Random *random2;
double beta = 0.5;
string dirGlobal = "data";

// Variaveis AG
double taxaCross = 0.6; // taxa de crossover
int tamTorneio = 3; // tamanho do torneio (usado na selecao por torneio)
bool elitismo = true; // true: elitismo ; false: sem elitismo
int nroMaxExec = 30; //30 // numero de repeticoes do AG
int maxGen = 500; //500 // numero maximo de geracoes
int lcrom = (reservoir_size + 1) * n_out;
double taxaMut = 1.0 / lcrom; // taxa de mutacao
int tamPop = 100;
int ag_crossover_type = 2;

// Variaveis DE
double **Madj_m; // Mean Adjacency Matrix (2-variable interaction)
double *weightVert_m; // Mean variable importance vector
int *vsort_aux; // auxiliar sorted vector of integers (used in different methods)
int LL_flag = 1; // linkage learning flag (0-without LL; 1-with online LL; 2-with offline LL)
int stop_cr = 1; // stop_criterion: 0-time; 1-nfeval
int stop_flag; // stop flag
long int nfeval; // number of fitness evaluations
double CR_DE = 0.9; // crossover probability: DE parameter CR
int de_crossover_type = 2; // crossover type: 1 - Binomial Crossover; 2 - VIntX; 3 - GbinX
int mutation_type = 2; // mutation type: 1 - DE/rand/1; 2 - DE/best/1
long int max_nfeval = 50000; // maximum nfeval for experiments with maximum number of fitness evaluations
double pLL = 0.2; // probability of testing LL in an offspring
double F_DE = 0.5; // differential weight: DE parameter F

// Simulação Parametros
double *bestX, *bestY, *pX, *pY;
int nsteps = 300;
int st_pos;
double bestFitness;
double *bestAcoes;
int nForward; //numero de vezes que andou para frente
int nRot45;
int nRotInv45;
int nRot90;
int gDireto;
int gProbMem;
int pBeta;
double **reservoir_activations_steps = nullptr;
double **output_activations_steps = nullptr;
double **best_reservoir_activations_steps = nullptr;
double **best_output_activations_steps = nullptr;

// Variaveis para salvar os dados
double *arq_media_fitness, *arq_melhor_fitness; // dados para serem gravados
double **arq_melhor_individuo; // dados para serem gravados
double **File_best_ind; // data to be stored: best individual
double *file_n_edges_eVIG; // data to be stored: number of edges of the eVIG
double *file_best_fitness; // data to be stored: best fitness, runtime