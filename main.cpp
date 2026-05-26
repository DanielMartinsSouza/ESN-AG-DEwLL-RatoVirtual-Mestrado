#include <iostream>
#include "src/parameters/parameters.h"

using namespace std;

int main() {
    dirGlobal = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/output";
    beta = 6;
    crossover_type = 2;
    reservoir_size = 10;
    lcrom = (reservoir_size + 1) * n_out;
    ga_run();
    dirGlobal = "/home/daniel/Documentos/Mestrado/ESN-AG-DEwLL-RatoVirtual/data";
    dewll_run();

    return 0;
}
