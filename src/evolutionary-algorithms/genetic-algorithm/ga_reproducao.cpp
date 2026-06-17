#include <iostream>
#include "../../parameters/parameters.h"

using namespace std;

double ga_mutacao(alelo valorAlelo) {
    if (random2->nextFloat() < taxaMut)
        return valorAlelo + random2->nextGaussian(0, 1);
    return valorAlelo;
}

void crossover_dois_pontos(alelo *pai1, alelo *pai2, alelo *filho1, alelo *filho2, int j) {
    int auxiliar, gene, cruzamento1 = 0, cruzamento2 = 0;
    if (random_dou() < taxaCross) {
        /* cruzamentos : verifica se pontos sao iguais */
        while (cruzamento1 == cruzamento2) {
            cruzamento1 = random_int(0, lcrom - 1); // define ponto de cruzamento entre 1 e l-1
            cruzamento2 = random_int(0, lcrom - 1); // define ponto de cruzamento entre 1 e l-1
        }
        /* ordena cruzamento 1 e 2 */
        if (cruzamento1 > cruzamento2) {
            auxiliar = cruzamento1;
            cruzamento1 = cruzamento2;
            cruzamento2 = auxiliar;
        }
    }
    if (elitismo == 1 && j < 2) {
        cruzamento1 = 0;
        cruzamento2 = 0;
    }
    /* gera Individuos */
    for (gene = 0; gene < lcrom; gene++) {
        if (gene < cruzamento1 || gene >= cruzamento2) {
            if (elitismo == 1 && j < 2) {
                filho1[gene] = pai1[gene]; // filho 1
                filho2[gene] = pai2[gene];
            } else {
                filho1[gene] = ga_mutacao(pai1[gene]); // filho 1
                filho2[gene] = ga_mutacao(pai2[gene]);
            }
        } else {
            filho1[gene] = ga_mutacao(pai2[gene]); // filho 1
            filho2[gene] = ga_mutacao(pai1[gene]);
        }
    }
}

void crossover_um_ponto(alelo *pai1, alelo *pai2, alelo *filho1, alelo *filho2, int j) {
    int gene, cruzamento1 = lcrom;
    if (random_dou() < taxaCross) {
        cruzamento1 = random_int(0, lcrom - 1); // define ponto de cruzamento entre 1 e l-1
    }
    if (elitismo == 1 && j < 2) {
        cruzamento1 = lcrom;
    }
    /* gera Individuos */
    for (gene = 0; gene < lcrom; gene++) {
        if (gene < cruzamento1) {
            // Elitismo
            if (elitismo == 1 && j < 2) {
                filho1[gene] = pai1[gene];
                filho2[gene] = pai2[gene];
            } else {
                filho1[gene] = ga_mutacao(pai1[gene]);
                filho2[gene] = ga_mutacao(pai2[gene]);
            }
        } else {
            filho1[gene] = ga_mutacao(pai2[gene]);
            filho2[gene] = ga_mutacao(pai1[gene]);
        }
    }
}

void crossover_uniforme(alelo *pai1, alelo *pai2, alelo *filho1, alelo *filho2, int j) {
    int gene;
    int mascara[lcrom]; // 1 = herda do pai1 | 0 = herda do pai2

    // Elitismo
    if (elitismo == 1 && j < 2) {
        for (gene = 0; gene < lcrom; gene++) {
            filho1[gene] = pai1[gene];
            filho2[gene] = pai2[gene];
        }
        return; // preserva os melhores sem crossover nem mutação//
    }

    // Gera máscara
    if (random_dou() < taxaCross) {
        for (gene = 0; gene < lcrom; gene++)
            mascara[gene] = random_int(0, 1);
    } else {
        for (gene = 0; gene < lcrom; gene++)
            mascara[gene] = 1; // Sem crossover: filho1 = pai1 e filho2 = pai2
    }

    // Aplica máscara e mutação, se mascara = 1 herda do pai, se mascara = 0 herda do pai "oposto"
    for (gene = 0; gene < lcrom; gene++) {
        if (mascara[gene] == 1) {
            filho1[gene] = ga_mutacao(pai1[gene]);
            filho2[gene] = ga_mutacao(pai2[gene]);
        } else {
            filho1[gene] = ga_mutacao(pai2[gene]);
            filho2[gene] = ga_mutacao(pai1[gene]);
        }
    }
}

void ga_crossover(alelo *pai1, alelo *pai2, alelo *filho1, alelo *filho2, int j) {
    if (ag_crossover_type == 1) {
        crossover_um_ponto(pai1, pai2, filho1, filho2, j); // Crossover 1 ponto
    } else if (ag_crossover_type == 2) {
        crossover_dois_pontos(pai1, pai2, filho1, filho2, j); // Crossover 2 pontos
    } else if (ag_crossover_type == 3) {
        crossover_uniforme(pai1, pai2, filho1, filho2, j); // Crossover uniforme
    }
}
