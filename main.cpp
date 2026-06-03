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

            crossover_type = 2;
            dirGlobal = path_prefix + "DECC2"; // Sugestão para diferenciar C2 de C3
            cout << "Executando DEwLL (Crossover 2) " << dirGlobal <<endl;
            dewll_run();

            crossover_type = 3;
            dirGlobal = path_prefix + "DECC3";
            cout << "Executando DEwLL (Crossover 3) " << dirGlobal << endl;
            dewll_run();
        }
    }
}

int main() {

    run_all_models();

    return 0;
}
