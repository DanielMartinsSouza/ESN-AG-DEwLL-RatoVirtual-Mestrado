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
    impressao(&popVelha, 0);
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

        impressao(&popVelha, gen);
    } while (gen < maxGen);
    arq_saida(nroExec);
}

void ga_salv_dados(int seed, int nroExec) {
    // 1. SALVAR SEED
    string dirAG = "output";
    string filename_seed = dirAG + "/seed_" + to_string(nroExec) + ".txt";
    ofstream ofs_seed(filename_seed);
    if (ofs_seed.is_open()) {
        ofs_seed << seed << "\n";
        ofs_seed.close();
    }

    // 2. SALVAR ESTATÍSTICAS DE MOVIMENTO (nForward)
    string filename_forward = dirAG + "/nForward_" + to_string(nroExec) + ".txt";
    ofstream ofs_forward(filename_forward);
    if (ofs_forward.is_open()) {
        ofs_forward << "nRot45;nRotInv45;nRot90;nForward;gDireto;gProbMem;pBeta;nsteps\n";
        ofs_forward << nRot45 << ";" << nRotInv45 << ";" << nRot90 << ";" << nForward << ";"
                    << gDireto << ";" << gProbMem << ";" << pBeta << ";" << nsteps << "\n";
        ofs_forward.close();
    }

    // 3. SALVAR POSIÇÕES (Trajetória)
    string filename_pos = dirAG + "/position_" + to_string(nroExec) + ".txt";
    ofstream ofs_pos(filename_pos);
    if (ofs_pos.is_open()) {
        for (int i = 0; i <= nsteps; i++) {
            ofs_pos << i << ";" << bestX[i] << ";" << bestY[i] << "\n";
        }
        ofs_pos.close();
    }

    // 4. SALVAR ATIVAÇÕES DA ESN (Reservatório e Saída)
    string filename_activations = dirAG + "/activations_steps_" + to_string(nroExec) + ".txt";
    ofstream ofs_steps(filename_activations);
    if (ofs_steps.is_open()) {
        ofs_steps << "Passo;Reservatorio(Ativacoes);Saida(Ativacoes)\n";
        for (int step = 0; step < nsteps; step++) {
            ofs_steps << step << ";";

            // Grava o vetor do reservatório separado por vírgulas
            for (int k = 0; k < reservoir_size; k++) {
                ofs_steps << best_reservoir_activations_steps[step][k];
                if (k < reservoir_size - 1) ofs_steps << ",";
            }

            ofs_steps << ";";

            // Grava o vetor de saída separado por vírgulas
            for (int l = 0; l < n_out; l++) {
                ofs_steps << best_output_activations_steps[step][l];
                if (l < n_out - 1) ofs_steps << ",";
            }
            ofs_steps << "\n";
        }
        ofs_steps.close();
    } else {
        cout << "Erro ao abrir arquivo de ativacoes!" << endl;
    }

    // 5. SALVAR AÇÕES EXECUTADAS
    string filename_actions = dirAG + "/actions_" + to_string(nroExec) + ".txt";
    ofstream ofs_actions(filename_actions);
    if (ofs_actions.is_open()) {
        ofs_actions << "Passo;Acao\n";
        for (int step = 0; step < nsteps; step++) {
            ofs_actions << step << ";" << bestAcoes[step] << "\n";
        }
        ofs_actions.close();
    } else {
        cout << "Erro ao abrir arquivo de acoes!" << endl;
    }

    cout << "Dados da ESN e Simulação salvos com sucesso em: " << dirAG << endl;
}

void ga_run() {
    aloc_ag_parametros();

    int seed = time(NULL);
    esn = new ESN(reservoir_size, sparsity, spectral_radius_d, n_out, input_size, n_examples, n_stab, seed);

    for (int nroExec = 0; nroExec < nroMaxExec; nroExec++) {
        bestFitness = numeric_limits<double>::min(); //menor double negativo
        random2 = new Random(1, nroExec + 1); // semente para gerar os numeros aleatorios

        // Visualizacao
        cout << "\tExecucao: " << nroExec << endl << endl;
        algGen(nroExec); // chama a execucao do AG para uma semente aleatoria

        ga_salv_dados(seed, nroExec);

        delete random2;
    } //for
    delete esn;
    desaloc_ag_parametros();
}
