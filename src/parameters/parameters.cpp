#include "parameters.h"

// Metodos e Variaveis da ESN
int reservoir_size = 30;
int n_out = 4;

// Variaveis Globais
populacao popVelha , popNova;

// Variaveis AG
int nroMaxExec = 30; //30 // numero de repeticoes do AG
int maxGen = 500; //500 // numero maximo de geracoes
int lcrom = (reservoir_size + 1) * n_out;
int tamPop = 100;

// Simulação Parametros
double *bestX, *bestY, *pX, *pY;
int nsteps = 300;

// Variaveis para salvar os dados
double *arq_media_fitness, *arq_melhor_fitness; // dados para serem gravados
double **arq_melhor_individuo; // dados para serem gravados
