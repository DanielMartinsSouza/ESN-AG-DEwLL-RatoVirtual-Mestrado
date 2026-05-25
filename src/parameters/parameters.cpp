#include "parameters.h"

// Metodos e Variaveis da ESN
ESN *esn;
int input_size = 8;
int reservoir_size = 30;
int n_out = 4;
double spectral_radius_d = 0.95;
double sparsity = 0.1;
int n_stab = 10;
int n_examples = 10;

// Variaveis Globais
populacao popVelha , popNova;
Random *random2;
double beta = 0.5;

// Variaveis AG
double taxaCross = 0.6;								// taxa de crossover
double taxaMut = 1.0/lcrom;							// taxa de mutacao
int tamTorneio = 3; // tamanho do torneio (usado na selecao por torneio)
bool elitismo = true; // true: elitismo ; false: sem elitismo
int nroMaxExec = 10; //30 // numero de repeticoes do AG
int maxGen = 50; //500 // numero maximo de geracoes
int lcrom = (reservoir_size + 1) * n_out;
int tamPop = 100;

// Simulação Parametros
double *bestX, *bestY, *pX, *pY;
int nsteps = 300;
int st_pos;
double bestFitness;
double* bestAcoes;
int nForward;//numero de vezes que andou pra frente
int nRot45;
int nRotInv45;
int nRot90;
int gDireto;
int gProbMem;
int pBeta;
double** reservoir_activations_steps = nullptr;
double** output_activations_steps = nullptr;
double** best_reservoir_activations_steps = nullptr;
double** best_output_activations_steps = nullptr;

// Variaveis para salvar os dados
double *arq_media_fitness, *arq_melhor_fitness; // dados para serem gravados
double **arq_melhor_individuo; // dados para serem gravados
