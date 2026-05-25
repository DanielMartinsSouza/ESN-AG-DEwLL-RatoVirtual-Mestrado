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
        ofs << popVelha.somaFitness << " ";      // soma fitness
        ofs << popVelha.maxFitness << " ";       // maior fitness
        ofs << popVelha.melhorIndividuo << " ";  // melhor individuo
        ofs << popVelha.melhorIndividuo2 << " "; // melhor2 individuo
        ofs << popVelha.mediaFitness << "\n";    // media fitness
        ofs.close();

        cout << "Populacao salva com sucesso!" << endl;
    } else {
        cout << "\nErro ao abrir o arquivo pop.dat!" << endl;
    }
}
