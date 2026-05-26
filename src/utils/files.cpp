#include <fstream>
#include <iomanip>
#include <iostream>
#include "../parameters/parameters.h"
using namespace std;

char nameDir[] = "output";

void apaga_arquivos(int nroExec) {
    string nome;

    nome = string(nameDir) + "/pop_" + to_string(nroExec) + ".dat";
    remove(nome.c_str());

    nome = string(nameDir) + "/MelhoresIndividuos_" + to_string(nroExec) + ".dat";
    remove(nome.c_str());

    nome = string(nameDir) + "/fit_" + to_string(nroExec) + ".dat";
    remove(nome.c_str());

    nome = string(nameDir) + "/mfi_" + to_string(nroExec) + ".dat";
    remove(nome.c_str());

    cout << "Arquivos apagados com sucesso!" << endl << endl;
}

void arq_saida(int nroExec) {
    int i;
    int gene;

    // Media do Fitness da Populacao
    string filename_fit = string(nameDir) + "/fit_" + to_string(nroExec) + ".dat";
    ofstream ofs_fit(filename_fit, ios::app);
    if (!ofs_fit.is_open()) {
        cout << "O arquivo de gravacao dos dados de Media do Fitness nao pode ser aberto " << endl;
        exit(1);
    }
    for (i = 1; i <= maxGen; i++) {
        ofs_fit << fixed << setprecision(3) << arq_media_fitness[i] << "\n";
    }
    ofs_fit.close();


    // Fitness do Melhor Individuo de Cada Geracao
    string filename_mfi = string(nameDir) + "/mfi_" + to_string(nroExec) + ".dat";
    ofstream ofs_mfi(filename_mfi, ios::app);
    if (!ofs_mfi.is_open()) {
        cout << "O arquivo de gravacao dos dados de Melhor Fitness nao pode ser aberto " << endl;
        exit(1);
    }
    for (i = 1; i <= maxGen; i++) {
        ofs_mfi << fixed << setprecision(3) << arq_melhor_fitness[i] << "\n";
    }
    ofs_mfi.close();


    // Melhor Individuo de Cada Geracao
    string filename_best = string(nameDir) + "/MelhoresIndividuos_" + to_string(nroExec) + ".dat";
    ofstream ofs_best(filename_best, ios::app);
    if (ofs_best.is_open()) {
        for (i = 1; i <= maxGen; i++) {
            for (gene = 0; gene < lcrom; gene++) {
                ofs_best << arq_melhor_individuo[i][gene] << " ";
            }
            ofs_best << "\n";
        }
        ofs_best.close();
        cout << "\nMelhores Individuos salvos com sucesso!" << endl;
    } else {
        cout << "\nErro ao abrir o arquivo!" << endl;
    }

    salv_pop(nroExec);
}

void salv_pop(int nroExec) {
    int i, gene;
    string filename = string(nameDir) + "/pop_" + to_string(nroExec) + ".dat";
    ofstream ofs(filename);

    if (ofs.is_open()) {
        // Salva populacao
        for (i = 0; i < tamPop; i++) {
            for (gene = 0; gene < lcrom; gene++) {
                ofs << popVelha.indiv[i].cromossomo[gene] << " ";
            }
            ofs << popVelha.indiv[i].fitness << "\n";
        }
        ofs << popVelha.somaFitness << " "; // soma fitness
        ofs << popVelha.maxFitness << " "; // maior fitness
        ofs << popVelha.melhorIndividuo << " "; // melhor individuo
        ofs << popVelha.melhorIndividuo2 << " "; // melhor2 individuo
        ofs << popVelha.mediaFitness << "\n"; // media fitness
        ofs.close();

        cout << "Populacao salva com sucesso!" << endl;
    } else {
        cout << "\nErro ao abrir o arquivo pop.dat!" << endl;
    }
}

void file_output(int total_runs, string dirDE) {
    int N = lcrom;

    // Construção da parte comum do nome do arquivo para evitar repeti��o
    string common_suffix = "_f_N" + to_string(N) +
                           "_ll" + to_string(LL_flag) +
                           "_m" + to_string(mutation_type) +
                           "_c" + to_string(crossover_type) + ".dat";

    // 3. Best fitness (BFI)
    string filename_bfi = dirDE + "/bfi" + common_suffix;
    ofstream ofs_bfi(filename_bfi);

    if (!ofs_bfi.is_open()) {
        cout << "O arquivo bfi a ser salvo n�o pode ser aberto" << endl;
        exit(1);
    }

    for (int i = 0; i < total_runs; i++) {
        ofs_bfi << fixed << setprecision(14) << file_best_fitness[i] << " ";
    }
    ofs_bfi.close();


    // 4. Best individuals (BIND)
    string filename_bind = dirDE + "/bind" + common_suffix;
    ofstream ofs_bind(filename_bind);
    if (!ofs_bind.is_open()) {
        cout << "O arquivo bind a ser salvo n�o pode ser aberto" << endl;
        exit(1);
    }

    for (int i = 0; i < total_runs; i++) {
        for (int gene = 0; gene < lcrom; gene++) {
            ofs_bind << fixed << setprecision(10) << File_best_ind[i][gene] << " ";
        }
        ofs_bind << "\n";
    }
    ofs_bind.close();
}

void simulacao_salv_dados(int seed, int nroExec, string dirFile) {
    // 1. SALVAR SEED
    string filename_seed = dirFile + "/seed_" + to_string(nroExec) + ".txt";
    ofstream ofs_seed(filename_seed);
    if (ofs_seed.is_open()) {
        ofs_seed << seed << "\n";
        ofs_seed.close();
    }

    // 2. SALVAR ESTATÍSTICAS DE MOVIMENTO (nForward)
    string filename_forward = dirFile + "/nForward_" + to_string(nroExec) + ".txt";
    ofstream ofs_forward(filename_forward);
    if (ofs_forward.is_open()) {
        ofs_forward << "nRot45;nRotInv45;nRot90;nForward;gDireto;gProbMem;pBeta;nsteps\n";
        ofs_forward << nRot45 << ";" << nRotInv45 << ";" << nRot90 << ";" << nForward << ";"
                << gDireto << ";" << gProbMem << ";" << pBeta << ";" << nsteps << "\n";
        ofs_forward.close();
    }

    // 3. SALVAR POSIÇÕES (Trajetória)
    string filename_pos = dirFile + "/position_" + to_string(nroExec) + ".txt";
    ofstream ofs_pos(filename_pos);
    if (ofs_pos.is_open()) {
        for (int i = 0; i <= nsteps; i++) {
            ofs_pos << i << ";" << bestX[i] << ";" << bestY[i] << "\n";
        }
        ofs_pos.close();
    }

    // 4. SALVAR ATIVAÇÕES DA ESN (Reservatório e Saída)
    string filename_activations = dirFile + "/activations_steps_" + to_string(nroExec) + ".txt";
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
    string filename_actions = dirFile + "/actions_" + to_string(nroExec) + ".txt";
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

    cout << "Dados da ESN e Simulação salvos com sucesso em: " << dirFile << endl;
}
