#include <iostream>
#include "../../parameters/parameters.h"
#include "../../core/estVIG2.h"
using namespace std;

void mutation_DErand1(alelo *offspring, int j) {
    int a, b, c;

    // Selection of the Parents
    a = j;
    while (a == j)
        a = random_int(0, tamPop - 1);
    b = j;
    while (b == j || b == a)
        b = random_int(0, tamPop - 1);
    c = j;
    while (c == j || c == a || c == b)
        c = random_int(0, tamPop - 1);

    // Transformation
    for (int gene = 0; gene < lcrom; gene++)
        offspring[gene] = popVelha.indiv[a].cromossomo[gene] + F_DE * (
                              popVelha.indiv[b].cromossomo[gene] - popVelha.indiv[c].cromossomo[gene]);
}

void mutation_DEbest1(alelo *offspring, int j) {
    int a, b, c;

    // Selection of the Parents
    a = popVelha.melhorIndividuo;
    b = j;
    while (b == j || b == a)
        b = random_int(0, tamPop - 1);
    c = j;
    while (c == j || c == a || c == b)
        c = random_int(0, tamPop - 1);

    // Transformation
    for (int gene = 0; gene < lcrom; gene++)
        offspring[gene] = popVelha.indiv[a].cromossomo[gene] + F_DE * (
                              popVelha.indiv[b].cromossomo[gene] - popVelha.indiv[c].cromossomo[gene]);
}

void dewll_mutation(alelo *offspring, int j) {
    if (mutation_type == 1)
        mutation_DErand1(offspring, j);
    else if (mutation_type == 2)
        mutation_DEbest1(offspring, j);
}

void UX_DE(alelo *parent1, alelo *parent2, alelo *offspring) {
    int jrand;
    double aux;

    jrand = random_int(0, lcrom - 1);
    for (int gene = 0; gene < lcrom; gene++) {
        aux = random_dou();
        if (aux < CR_DE || gene == jrand)
            offspring[gene] = parent1[gene];
        else
            offspring[gene] = parent2[gene];
    }
}

void dewll_crossover(alelo *parent1, alelo *parent2, alelo *offspring, estVIG2 *eVIG_instance, double pdyn) {
    if (de_crossover_type == 1) {
        UX_DE(parent1, parent2, offspring); // Binomial Crossover
    } else if (de_crossover_type == 2) {
        if (random_dou() < pdyn) {
            UX_DE(parent1, parent2, offspring); // Binomial Crossover
        } else {
            eVIG_instance->VIntCrossover_DE(parent1, parent2, offspring); // Variable Interaction Crossover (VIntX)
        }
    } else if (de_crossover_type == 3) {
        if (random_dou() < pdyn) {
            UX_DE(parent1, parent2, offspring); // Binomial Crossover
        } else {
            eVIG_instance->GbinX(parent1, parent2, offspring); // Group-wise Binomial Crossover (GbinX)
        }
    }
}
