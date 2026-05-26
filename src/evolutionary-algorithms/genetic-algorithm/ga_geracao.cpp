#include <iostream>
#include "../../parameters/parameters.h"
using namespace std;

void ga_geracao(int gen) {
    int j = 0, pai1, pai2;

    do {
        // Escolha dos Pais
        pai1 = ga_selecao(&popVelha, j);
        pai2 = ga_selecao(&popVelha, j + 1);

        // Reproducao
        ga_crossover(popVelha.indiv[pai1].cromossomo, popVelha.indiv[pai2].cromossomo, popNova.indiv[j].cromossomo,
                     popNova.indiv[j + 1].cromossomo, j);


        // Filho j
        popNova.indiv[j].fitness = calcFitness(popNova.indiv[j].cromossomo);
        popNova.indiv[j].pai1 = pai1; // pai 1 do filho j
        popNova.indiv[j].pai2 = pai2; // pai 2 do filho j
        // Filho j + 1
        popNova.indiv[j + 1].fitness = calcFitness(popNova.indiv[j + 1].cromossomo);
        popNova.indiv[j + 1].pai1 = pai1; // pai 1 do filho j+1
        popNova.indiv[j + 1].pai2 = pai2; // pai 2 do filho j+1

        j = j + 2; // incremento do �ndice do individuo
    } while (j < tamPop);
}
