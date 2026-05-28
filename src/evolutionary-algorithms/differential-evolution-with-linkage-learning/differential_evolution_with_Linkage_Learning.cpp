#include <cmath>
#include <iostream>
#include <limits>
#include "../../core/estVIG2.h"
#include "../../parameters/parameters.h"
using namespace std;

void aloc_de_parametros() {
    popVelha.indiv = aloc_vectorind(tamPop);
    popNova.indiv = aloc_vectorind(tamPop);
    for (int num_ind = 0; num_ind < tamPop; num_ind++) {
        popVelha.indiv[num_ind].cromossomo = aloc_vectord(lcrom);
        popNova.indiv[num_ind].cromossomo = aloc_vectord(lcrom);
    }
    bestAcoes = new double[nsteps + 1];
    pX = new double[nsteps + 1];
    pY = new double[nsteps + 1];
    bestX = new double[nsteps + 1];
    bestY = new double[nsteps + 1];

    // Allocation of vectors and matrices
    File_best_ind = aloc_matrixd(nroMaxExec, lcrom);
    file_best_fitness = aloc_vectord(nroMaxExec);
    file_n_edges_eVIG = aloc_vectord(nroMaxExec);
    vsort_aux = aloc_vectori(lcrom); // Auxiliar sorted vector of integers (used in different methods)
    for (int i = 0; i < lcrom; i++)
        vsort_aux[i] = i;
    if (LL_flag > 0) {
        weightVert_m = aloc_vectord(lcrom);
        Madj_m = aloc_matrixd(lcrom, lcrom);
        for (int i = 0; i < lcrom; i++)
            for (int j = 0; j < lcrom; j++)
                Madj_m[i][j] = 0.0;
    }
}

void desaloc_de_parametros() {
    delete[] bestAcoes;
    delete [] pX;
    delete [] pY;
    delete [] bestX;
    delete [] bestY;
    for (int num_ind = 0; num_ind < tamPop; num_ind++) {
        delete [] popVelha.indiv[num_ind].cromossomo;
        delete [] popNova.indiv[num_ind].cromossomo;
    }
    delete [] popVelha.indiv;
    delete [] popNova.indiv;

    // Desallocation of vectors and matrices
    desaloc_matrixd(File_best_ind, nroMaxExec);
    if (LL_flag > 0) {
        desaloc_matrixd(Madj_m, lcrom);
        delete [] weightVert_m;
    }
    delete [] file_best_fitness;
    delete [] file_n_edges_eVIG;
    delete [] vsort_aux;
}

void print_data(populacao *pop_velha, int n_run, int gen) {
    cout << "Generation:" << gen << ", nfeval:" << nfeval << ", run: " << n_run << endl;
    cout << "Best individual:" << pop_velha->melhorIndividuo << endl;
    cout << "Fitness of the best individual:" << pop_velha->maxFitness << endl;
    cout << "Mean fitness: " << pop_velha->mediaFitness << endl;
};

void initiatePop(estVIG2 *est_vig2, int n_run, int gen) {
    int numIndiv = 0;

    while (numIndiv < tamPop) {
        for (int gene = 0; gene < lcrom; gene++) {
            popVelha.indiv[numIndiv].cromossomo[gene] = random2->nextFloat(-1, 1);
        }
        popVelha.indiv[numIndiv].fitness = calcFitness(popVelha.indiv[numIndiv].cromossomo);
        // Armazena Fitness do Individuo
        numIndiv++;
    }

    file_best_fitness[n_run] = popVelha.indiv[0].fitness;
    for (int i = 0; i < lcrom; i++)
        File_best_ind[n_run][i] = popVelha.indiv[0].cromossomo[i];
    dewll_estatistica(&popVelha, n_run, est_vig2->n_edges_eVIG);
    //print_data(&popVelha, n_run, gen);
}

void dewll_geracao(int n_run, estVIG2 *eVIG_instance) {
    int j = 0;
    individuo y, xnew;
    double pdyn;

    y.cromossomo = aloc_vectord(lcrom);
    xnew.cromossomo = aloc_vectord(lcrom);

    do {
        pdyn = exp(-2.0 * (nfeval - 1.0) / max_nfeval);
        // remember that there are initial fitness evaluations for the offline LL
        //cout<<pdyn<<endl;

        // reproduction
        dewll_mutation(y.cromossomo, j);
        dewll_crossover(y.cromossomo, popVelha.indiv[j].cromossomo, xnew.cromossomo, eVIG_instance, pdyn);

        // Evaluation of the offspring xnew
        xnew.fitness = calcFitness(xnew.cromossomo);

        // (online) Linkage Learning
        if (LL_flag == 1 && stop_flag == 0 && random_dou() < pLL * pdyn)
            xnew.fitness = LinkageLearning(xnew.cromossomo, popVelha.indiv[j].cromossomo, eVIG_instance, xnew.fitness);
        // Selection for next population
        if (xnew.fitness > popVelha.indiv[j].fitness) {
            for (int gene = 0; gene < lcrom; gene++)
                popNova.indiv[j].cromossomo[gene] = xnew.cromossomo[gene];
            popNova.indiv[j].fitness = xnew.fitness;
        } else {
            for (int gene = 0; gene < lcrom; gene++)
                popNova.indiv[j].cromossomo[gene] = popVelha.indiv[j].cromossomo[gene];
            popNova.indiv[j].fitness = calcFitness(popNova.indiv[j].cromossomo);
        }


        j = j + 1;
    } while (j < tamPop && stop_flag == 0);

    delete [] y.cromossomo;
    delete [] xnew.cromossomo;
}

void dewll(int n_run) {
    // Initialization
    stop_flag = 0;
    nfeval = 0; // number of fitness evaluations
    int gen = 0; // generation
    estVIG2 *eVIG_instance = new estVIG2(lcrom, CR_DE, LL_flag, crossover_type); // from class estVIG2 (estVIG2.h)

    initiatePop(eVIG_instance, n_run, gen); // initiating population

    // Iterations of the Optimizer
    do {
        gen++; // generation index

        dewll_geracao(n_run, eVIG_instance); // generation procedure
        dewll_estatistica(&popNova, n_run, eVIG_instance->n_edges_eVIG);

        // popVelha=popNova
        individuo *aux;
        aux = popVelha.indiv;
        popVelha = popNova;
        popNova.indiv = aux;

        //print_data(&popVelha, n_run, gen);
    } while (stop_flag == 0);

    // for LL
    file_n_edges_eVIG[n_run] = eVIG_instance->n_edges_eVIG;
    //eVIG_instance->print();
    if (LL_flag > 0) {
        for (int i = 0; i < lcrom; i++) {
            weightVert_m[i] += eVIG_instance->weightVert[i];
            if (n_run == nroMaxExec - 1) {
                weightVert_m[i] /= nroMaxExec;
            }
            for (int j = 0; j < lcrom; j++) {
                Madj_m[i][j] += eVIG_instance->Madj[i][j];
                if (n_run == nroMaxExec - 1) {
                    Madj_m[i][j] /= nroMaxExec;
                }
            }
        }
        if (n_run == nroMaxExec - 1) {
            // Save eVIG
            eVIG_instance->save(Madj_m, weightVert_m, LL_flag, mutation_type, crossover_type, dirGlobal);
        }
    }


    delete eVIG_instance;
}

void dewll_run() {
    aloc_de_parametros();

    for (int n_run = 0; n_run < nroMaxExec; n_run++) {
        bestFitness = numeric_limits<double>::min(); //menor double negativo
        random2 = new Random(1, n_run + 1); // semente para gerar os numeros aleatorios
        int seed = time(nullptr);
        esn = new ESN(reservoir_size, sparsity, spectral_radius_d, n_out, input_size, n_examples, n_stab, seed);
        cout << "Run:" << n_run << ", random seed: " << n_run + 1 << endl;
        //srand(n_run + 1); // random seed  (for run)
        dewll(n_run); // run DE
        simulacao_salv_dados(seed, n_run, dirGlobal);
        delete random2;
        delete esn;
    }

    file_output(nroMaxExec, dirGlobal); // save data
    desaloc_de_parametros();
}
