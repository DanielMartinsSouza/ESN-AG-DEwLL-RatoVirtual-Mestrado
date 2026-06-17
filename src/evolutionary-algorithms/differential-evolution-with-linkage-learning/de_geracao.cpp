#include <cmath>
#include <iostream>
#include "../../parameters/parameters.h"
using namespace std;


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