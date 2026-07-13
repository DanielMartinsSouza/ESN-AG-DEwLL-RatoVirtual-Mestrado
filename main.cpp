#include <iostream>
#include <vector>

#include "src/parameters/parameters.h"

using namespace std;

void run_all_models() {
    vector<int> neurons_configs = {10, 20, 30, 40, 50};
    vector<double> beta_configs = {0.5, 6.0};

    string base_path = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/Data/";

    for (const int size : neurons_configs) {
        reservoir_size = size;
        lcrom = (reservoir_size + 1) * n_out;

        string size_folder = to_string(reservoir_size) + "Neuronios/";

        for (double b : beta_configs) {
            beta = b;

            string beta_str = (b == 0.5) ? "05" : "6";
            string beta_folder = "Beta" + beta_str + "/";

            string path_prefix = base_path + size_folder + beta_folder;

            dirGlobal = path_prefix + "AG";
            cout << "Executando AG " << dirGlobal << endl;
            ga_run();

            de_crossover_type = 2;
            dirGlobal = path_prefix + "DECC2";
            cout << "Executando DEwLL (Crossover 2) " << dirGlobal <<endl;
            dewll_run();

            de_crossover_type = 3;
            dirGlobal = path_prefix + "DECC3";
            cout << "Executando DEwLL (Crossover 3) " << dirGlobal << endl;
            dewll_run();
        }
    }
}

void run_hyperparameter_tuning_AG() {

    reservoir_size = 20;
    beta = 6.0;
    lcrom = (reservoir_size + 1) * n_out;

    vector<double> taxaCross_configs = {0.4, 0.6, 0.8};
    vector<int> tamPop_configs = {50, 100, 150};
    vector<double> taxaMut_fatores = {1.0, 2.0, 3.0};
    vector<int> crossover_configs = {1, 2, 3};

    string base_path = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/Data/Tuning_AG_11072026/";
    cout << "Grid Search de Hiperparâmetros para o AG" << endl;

    for (int cross_type : crossover_configs) {
        ag_crossover_type = cross_type;
        string cross_str = "AGCC" + to_string(ag_crossover_type);

        for (double cross : taxaCross_configs) {
            taxaCross = cross;

            for (int pop : tamPop_configs) {
                tamPop = pop;
                maxGen = (50000/tamPop)-1;
                for (double fator_mut : taxaMut_fatores) {
                    taxaMut = fator_mut / lcrom;

                    string cr_str = "CR" + to_string((int)(cross * 10));
                    string pop_str = "Pop" + to_string(pop);
                    string mut_str = "Mut" + to_string((int)fator_mut) + "lcrom";

                    dirGlobal = base_path + cross_str + "/" + cr_str + "/" + pop_str + "/" + mut_str;

                    cout << "\n=========================================" << endl;
                    cout << "Executando AG (" << cross_str << ") com:" << endl;
                    cout << " -> Taxa Crossover: " << taxaCross << endl;
                    cout << " -> Tam. População: " << tamPop << endl;
                    cout << " -> Taxa Mutação: " << fator_mut << "/" << lcrom << " (" << taxaMut << ")" << endl;
                    cout << " -> Diretorio: " << dirGlobal << endl;
                    cout << "=========================================" << endl;

                    ga_run();
                }
            }
        }
    }

    cout << "\n Ajuste de hiperparâmetros concluído!" << endl;
}

void run_hyperparameter_tuning_DE() {
    reservoir_size = 20;
    beta = 6.0;
    lcrom = (reservoir_size + 1) * n_out;

    vector<double> F_configs = {0.5, 0.7, 0.9};
    vector<double> CR_configs = {0.8, 0.9, 1.0};
    vector<int> tamPop_configs = {50, 100, 150};
    vector<int> crossover_configs = {1, 2, 3};

    string base_path = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/Data/Tuning_DE_11072026/";
    cout << "Grid Search de Hiperparâmetros para o DEwLL" << endl;

    for (int cross_type : crossover_configs) {
        de_crossover_type = cross_type;
        string cross_str = "DECC" + to_string(de_crossover_type);

        for (double f : F_configs) {
            F_DE = f;
            string f_str = "F" + to_string((int)(f * 10));

            for (double cr : CR_configs) {
                CR_DE = cr;
                string cr_str = "CR" + to_string((int)(cr * 10));

                for (int pop : tamPop_configs) {
                    tamPop = pop;
                    string pop_str = "Pop" + to_string(pop);

                    dirGlobal = base_path + cross_str + "/" + f_str + "/" + cr_str + "/" + pop_str;

                    cout << "\n=========================================" << endl;
                    cout << "Executando DEwLL (" << cross_str << ") com:" << endl;
                    cout << " -> F (Fator Mutação): " << F_DE << endl;
                    cout << " -> CR (Crossover Prob): " << CR_DE << endl;
                    cout << " -> Tam. População: " << tamPop << endl;
                    cout << " -> Diretorio: " << dirGlobal << endl;
                    cout << "=========================================" << endl;

                    dewll_run();
                }
            }
        }
    }
    cout << "\n Ajuste de hiperparâmetros do DEwLL concluído!" << endl;
}

void run_best_models_comparison() {
    vector<int> neurons_configs = {20, 30, 40, 50};
    vector<double> beta_configs = {0.5, 6.0};

    string base_path = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/Data/Experimento_Final_11072026/";

    for (const int size : neurons_configs) {
        reservoir_size = size;
        lcrom = (reservoir_size + 1) * n_out;

        string size_folder = to_string(reservoir_size) + "Neuronios/";

        for (double b : beta_configs) {
            beta = b;

            string beta_str = (b == 0.5) ? "05" : "6";
            string beta_folder = "Beta" + beta_str + "/";

            string path_prefix = base_path + size_folder + beta_folder;

            ag_crossover_type = 2;
            taxaCross = 0.4;
            tamPop = 100;
            taxaMut = 1.0 / lcrom;
            maxGen = (50000/tamPop)-1;

            dirGlobal = path_prefix + "AG";

            cout << "\n=========================================" << endl;
            cout << "Executando MELHOR AG (" << reservoir_size << " Neurônios | Beta " << beta_str << ")" << endl;
            cout << " -> Config: AGCC" << ag_crossover_type << " | CR: " << taxaCross << " | Pop: " << tamPop << " | Mut: " << taxaMut << endl;
            cout << " -> Diretorio: " << dirGlobal << endl;
            cout << "=========================================" << endl;

            ga_run();

            de_crossover_type = 3;
            F_DE = 0.5;
            CR_DE = 0.8;
            tamPop = 100;

            dirGlobal = path_prefix + "DEwLL";

            cout << "\n=========================================" << endl;
            cout << "Executando MELHOR DEwLL (" << reservoir_size << " Neurônios | Beta " << beta_str << ")" << endl;
            cout << " -> Config: DECC" << de_crossover_type << " | F: " << F_DE << " | CR: " << CR_DE << " | Pop: " << tamPop << endl;
            cout << " -> Diretorio: " << dirGlobal << endl;
            cout << "=========================================" << endl;

            dewll_run();
        }
    }
    cout << "\n--- Todos os experimentos com os melhores modelos foram finalizados! ---" << endl;
}

int main() {
    //run_hyperparameter_tuning_AG();
    //run_hyperparameter_tuning_DE();
    run_best_models_comparison();
    return 0;
}
