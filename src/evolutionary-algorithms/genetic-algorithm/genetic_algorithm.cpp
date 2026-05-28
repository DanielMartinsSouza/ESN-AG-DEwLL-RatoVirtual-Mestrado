#include <fstream>
#include <iostream>
#include <limits>
#include "../../parameters/parameters.h"

using namespace std;

void aloc_ag_parametros() {
    bestAcoes = new double[nsteps + 1];
    arq_media_fitness = aloc_vectord(maxGen + 1);
    arq_melhor_fitness = aloc_vectord(maxGen + 1);
    popVelha.indiv = aloc_vectorind(tamPop);
    popNova.indiv = aloc_vectorind(tamPop);
    for (int num_ind = 0; num_ind < tamPop; num_ind++) {
        popVelha.indiv[num_ind].cromossomo = aloc_vectord(lcrom);
        popNova.indiv[num_ind].cromossomo = aloc_vectord(lcrom);
    }
    arq_melhor_individuo = aloc_matrixd(maxGen + 1, lcrom);

    pX = new double[nsteps + 1];
    pY = new double[nsteps + 1];
    bestX = new double[nsteps + 1];
    bestY = new double[nsteps + 1];
}

void desaloc_ag_parametros() {
    delete[] bestAcoes;
    delete [] pX;
    delete [] pY;
    delete [] bestX;
    delete [] bestY;
    delete [] arq_media_fitness;
    delete [] arq_melhor_fitness;
    for (int num_ind = 0; num_ind < tamPop; num_ind++) {
        delete [] popVelha.indiv[num_ind].cromossomo;
        delete [] popNova.indiv[num_ind].cromossomo;
    }
    delete [] popVelha.indiv;
    delete [] popNova.indiv;
    desaloc_matrixd(arq_melhor_individuo, maxGen + 1);
}

void impressao(populacao *pop, int gen) {
    cout << "Geracao: " << gen << endl;
    cout << "Individuo com melhor fitness: " << pop->melhorIndividuo << endl;
    cout << "Fitness do melhor Individuo: " << pop->maxFitness << endl;
    cout << "Media do Fitness da geracao: " << pop->mediaFitness << endl << endl << endl;
}

void inicializacao(int nroExec) {
    apaga_arquivos(nroExec);
    int gene, numIndiv = 0;

    while (numIndiv < tamPop) {
        for (gene = 0; gene < lcrom; gene++) {
            popVelha.indiv[numIndiv].cromossomo[gene] = random2->nextFloat(-1, 1);
        }
        popVelha.indiv[numIndiv].fitness = calcFitness(popVelha.indiv[numIndiv].cromossomo);
        // Armazena Fitness do Individuo
        numIndiv++;
    }
    ga_estatistica(&popVelha, 0);
    //impressao(&popVelha, 0);
}

void algGen(int nroExec) {
    int gen = 0;

    inicializacao(nroExec); // procedimento para inicialização das variáveis e da população

    do {
        gen = gen + 1; // número de gerações
        ga_geracao(gen);
        ga_estatistica(&popNova, gen);

        individuo *aux;
        aux = popVelha.indiv;
        popVelha = popNova;
        popNova.indiv = aux;

        //impressao(&popVelha, gen);
    } while (gen < maxGen);

    arq_saida(nroExec);
}

void ga_run() {
    aloc_ag_parametros();

    for (int nroExec = 0; nroExec < nroMaxExec; nroExec++) {
        bestFitness = numeric_limits<double>::min(); //menor double negativo
        random2 = new Random(1, nroExec + 1); // semente para gerar os numeros aleatorios
        int seed = time(nullptr);
        esn = new ESN(reservoir_size, sparsity, spectral_radius_d, n_out, input_size, n_examples, n_stab, seed);
        // Visualizacao
        cout << "\tExecucao: " << nroExec << endl << endl;
        algGen(nroExec); // chama a execucao do AG para uma semente aleatoria
        simulacao_salv_dados(seed, nroExec, dirGlobal);
        delete random2;
        delete esn;
    } //for
    desaloc_ag_parametros();
}
