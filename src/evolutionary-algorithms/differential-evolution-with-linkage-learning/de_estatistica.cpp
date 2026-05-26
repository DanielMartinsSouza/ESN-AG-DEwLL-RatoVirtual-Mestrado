#include <iostream>
#include "../../parameters/parameters.h"
using namespace std;

void dewll_estatistica(populacao *pop, int n_run, int n_edges_eVIG) {
    if (stop_flag == 0) {
        pop->somaFitness = pop->indiv[0].fitness; // sum of the fitness in the population
        pop->maxFitness = pop->indiv[0].fitness; // maximum fitness in the population
        pop->melhorIndividuo = 0; // best individual in the population
        if (pop->indiv[0].fitness > file_best_fitness[n_run]) {
            file_best_fitness[n_run] = pop->indiv[0].fitness;
            for (int gene = 0; gene < lcrom; gene++)
                File_best_ind[n_run][gene] = pop->indiv[0].cromossomo[gene];
        }
        for (int j = 1; j < tamPop; j++) {
            pop->somaFitness = pop->somaFitness + pop->indiv[j].fitness;
            if (pop->indiv[j].fitness > pop->maxFitness) {
                pop->maxFitness = pop->indiv[j].fitness;
                pop->melhorIndividuo = j;
            }
            if (pop->indiv[j].fitness > file_best_fitness[n_run]) {
                file_best_fitness[n_run] = pop->indiv[j].fitness;
                for (int gene = 0; gene < lcrom; gene++)
                    File_best_ind[n_run][gene] = pop->indiv[j].cromossomo[gene];
            }
        }

        pop->mediaFitness = pop->somaFitness / tamPop; // mean fitness in the population
    }
}
