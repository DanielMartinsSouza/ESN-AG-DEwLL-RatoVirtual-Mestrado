#include "estVIG2.h"
#include "Graph.h"
#include "../parameters/parameters.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <list>
using namespace std;

estVIG2::estVIG2(int N, double CR, int LL_f, int cr_type_f) {
    this->CR = CR;
    // Parameters for eVIG
    this->N = N;
    this->LL_f = LL_f;
    this->cr_type = cr_type_f;
    n_edges_eVIG = 0;
    if (LL_f > 0) {
        sum_weightEdge = 0.0;
        max_k = 10; // Maximum number of edges stored for each vertex for VIntX
        max_k_cr = 2; // Maximum number of edges used for each vertex for VIntX in Grec

        // Create adjacenty matrix for Variable Interaction Graph (VIT
        Madj = aloc_matrixd(N, N);
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                Madj[i][j] = 0.0;


        max_weightEdge = 0.0;
        // Weights of the vertices(variable importance)
        M_max_weigths = aloc_matrixd(N, max_k); // allocation of the matrix
        M_max_weigths_v = aloc_matrixi(N, max_k); // allocation of the matrix
        weightVert = new double [N];
        size_M_max_weigths = new int [N];
        if (LL_f == 1 && cr_type == 2) {
            for (int i = 0; i < N; i++) {
                weightVert[i] = 0.0; // initially, the variable importance is zero
                size_M_max_weigths[i] = 0;
                for (int j = 0; j < max_k; j++) {
                    M_max_weigths[i][j] = 0.0;
                    M_max_weigths_v[i][j] = -1;
                }
            }
        }

        // statistics
        n_cross = 0;
        n_comp_avg = 0;
        max_size_avg = 0;
    }
}

estVIG2::~estVIG2(void) {
    if (LL_f > 0) {
        delete [] weightVert;
        delete [] size_M_max_weigths;
        desaloc_matrixd(Madj, N);
        desaloc_matrixi(M_max_weigths_v, N);
        desaloc_matrixd(M_max_weigths, N);
    }
}

void estVIG2::save(double **Madj_s, const double *weightVert_s, const int ll_type, const int m_type,
                   const int c_type, string dirDE) const {
    // Construção do sufixo comum para os nomes dos arquivos
    string common_suffix = "_f_N" + to_string(N) +
                           "_ll" + to_string(ll_type) +
                           "_m" + to_string(m_type) +
                           "_c" + to_string(c_type) + ".csv";

    // --- 1. Salvando a Matriz de Adjacência (Edges) ---
    // Uso do dirDE para definir o caminho da pasta
    string filename_edge = dirDE + "/eVIGm_edge" + common_suffix;
    ofstream ofs_edge(filename_edge);

    if (!ofs_edge.is_open()) {
        cout << "O arquivo eVIGm_edge em " << dirDE << " nao pode ser aberto" << endl;
        exit(1);
    }

    double sum_M = 1.0;
    if (LL_f == 1) {
        sum_M = 0.0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                sum_M += Madj_s[i][j];
            }
        }
    }

    // Escrita da matriz formatada
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            ofs_edge << fixed << setprecision(8) << (Madj_s[i][j] / sum_M);

            if (j < N - 1) {
                ofs_edge << ", ";
            }
        }
        if (i < N - 1) {
            ofs_edge << "\n";
        }
    }
    ofs_edge.close();

    // --- 2. Salvando os Pesos dos Vértices (se LL_f == 1) ---
    if (LL_f == 1) {
        string filename_vert = dirDE + "/eVIGm_vert" + common_suffix;
        ofstream ofs_vert(filename_vert);

        if (!ofs_vert.is_open()) {
            cout << "O arquivo eVIGm_vert em " << dirDE << " nao pode ser aberto" << endl;
            exit(1);
        }

        double sum_w = 0.0;
        for (int i = 0; i < N; i++) {
            sum_w += weightVert_s[i];
        }

        for (int i = 0; i < N; i++) {
            ofs_vert << fixed << setprecision(8) << (weightVert_s[i] / sum_w);

            if (i < N - 1) {
                ofs_vert << ", ";
            }
        }
        ofs_vert.close();
    }
}

void estVIG2::VIntCrossover_DE(double *parent1, double *parent2, double *offspring) {
    int i, j, c, n_comp, n_vert = 0, var_index, var_index_next, *comp_id, *map_var2vert, *map_vert2var, max_k_aux;
    list<int>::iterator ii;
    Graph *G_rec;
    recomb_comp *comp;

    comp_id = new int[N]; // indicates the recombining component associated with each variable
    map_var2vert = new int[N]; // vector used to map variables to vertices
    map_vert2var = new int[N]; // vector used to map vertices to variables
    // statistics
    int max_size = 0;
    n_cross++; // number of times that crossover is applied
    
    // Assigning common variables
    for (i = 0; i < N; i++) {
        //if ( parent1[i]!=parent2[i] ){
        if (fabs(parent1[i] - parent2[i]) > EPS4) {
            map_var2vert[i] = n_vert;
            map_vert2var[n_vert] = i;
            n_vert++;
        } else {
            map_var2vert[i] = -1;
            if (random_dou() < CR) {
                offspring[i] = parent1[i];
            } else {
                offspring[i] = parent2[i];
            }
        }
    }

    if (n_vert > 0) {
        // Step 1: Creating the recombination graph
        //  The recombination graph is created with a maximum of max_k*N edges (see observation in the definition of max_k) --> this is O(N max_k) -> because max_k is O(1), then it is O(N)
        //  remember that the max_k -th maximum weight of the i-th vertex is M_max_weigths[i][max_k-1]

        G_rec = new Graph(n_vert); // recombination graph
        for (var_index = 0; var_index < n_vert; var_index++) {
            i = map_vert2var[var_index];
            if (max_k_cr > size_M_max_weigths[i]) {
                max_k_aux = size_M_max_weigths[i];
            } else {
                max_k_aux = max_k_cr;
            }
            for (int k = 0; k < max_k_aux; k++) {
                if (max_k_cr >= size_M_max_weigths[i]) {
                    j = M_max_weigths_v[i][k];
                } else {
                    j = M_max_weigths_v[i][random_int(0, size_M_max_weigths[i] - 1)];
                }
                var_index_next = map_var2vert[j];
                if (var_index_next > -1 && G_rec->isThereEdge(var_index, var_index_next) == 0) {
                    G_rec->addUndirectedEdge(var_index, var_index_next);
                }
            }
        }

        // Step 2: Finding the connected components of G_rec
        //G_rec->printGraph();
        G_rec->connectedComponents(comp_id);

        n_comp = 0; // number of components
        for (i = 0; i < n_vert; i++)
            if (comp_id[i] > n_comp)
                n_comp = comp_id[i];
        n_comp++; // remember that the first component has label 0

        comp = new recomb_comp[n_comp]; // recombining components
        for (i = 0; i < n_comp; i++) {
            comp[i].size = 0;
        }

        for (i = 0; i < n_vert; i++) {
            comp[comp_id[i]].size += 1;
        }
        for (i = 0; i < n_vert; i++) {
            j = map_vert2var[i];
            c = comp_id[i];
            comp[c].var_id.push_back(j);
        }

        // Step 3: Generating offspring
        for (i = 0; i < n_comp; i++) {
            // statistics
            if (comp[i].size > max_size)
                max_size = comp[i].size;
            if (comp[i].size > 1)
                n_comp_avg++;
            if (random_dou() < CR) {
                // Variables in the i-th component for the offspring come from parent 1
                ii = comp[i].var_id.begin();
                while (ii != comp[i].var_id.end()) {
                    offspring[*ii] = parent1[*ii];
                    ii++;
                }
            } else {
                /// Variables in the i-th component for the offspring come from parent 2
                ii = comp[i].var_id.begin();
                while (ii != comp[i].var_id.end()) {
                    offspring[*ii] = parent2[*ii];
                    ii++;
                }
            }
        }

        // statistics
        max_size_avg += max_size;

        delete [] comp;
        delete G_rec;
    }


    delete [] comp_id;
    delete [] map_var2vert;
    delete [] map_vert2var;
}

void estVIG2::GbinX(double *parent1, double *parent2, double *offspring) {
    int a, b, n_comp, *Z_AG, *PI_AG, *comp_id, *comp_set;
    double epsilon_GbinX;

    epsilon_GbinX = sum_weightEdge / (N * (N - 1)) + EPS2; // epsilon_GbinX: average weight

    // Adaptive Grouping (AG)
    Z_AG = new int[N];
    PI_AG = new int[N];
    comp_id = new int[N];

    for (int i = 0; i < N; i++)
        Z_AG[i] = 0;
    rand_perm_size(vsort_aux, PI_AG, N, N);
    n_comp = 0; // number of components
    for (int i = 0; i < N; i++) {
        a = PI_AG[i];
        if (Z_AG[a] == 0) {
            Z_AG[a] = 1;
            comp_id[a] = n_comp;
            for (b = 0; b < N; b++) {
                if (Z_AG[b] == 0 && Madj[a][b] >= epsilon_GbinX) {
                    comp_id[b] = n_comp;
                    Z_AG[b] = 1;
                }
            }

            n_comp++;
        }
    }

    // Group-wise Binomial Crossover (GbinX)
    comp_set = new int[n_comp];
    for (int i = 0; i < n_comp; i++) {
        if (random_dou() < CR)
            comp_set[i] = 1; // variables in the i-th component for the offspring come from parent 1
        else
            comp_set[i] = 2; // variables in the i-th component for the offspring come from parent 2
    }
    for (int i = 0; i < N; i++) {
        if (comp_set[comp_id[i]] == 1)
            offspring[i] = parent1[i];
        else
            offspring[i] = parent2[i];
    }

    delete [] comp_set;
    delete [] Z_AG;
    delete [] PI_AG;
    delete [] comp_id;
}

void estVIG2::wVert(int a, double w) {
    if (w > weightVert[a]) {
        weightVert[a] = w;
        //  weight of the vertex (variable importance) is the maximum (for all calls of wVert(int a, double w))
        if (w > max_weightVert)
            max_weightVert = w; // update maximum vertex weight
    }
}

void estVIG2::addEdge(int a, int b, double w) {
    int j, max_k_1;
    double w_old;

    if (w > Madj[a][b]) {
        if (Madj[a][b] <= EPS2)
            n_edges_eVIG += 2;
        w_old = Madj[a][b];
        Madj[a][b] = w;
        Madj[b][a] = w;

        sum_weightEdge = sum_weightEdge - 2 * w_old + 2 * w; // update sum of the weights
        if (w > max_weightEdge)
            max_weightEdge = w; // update maximum edge weight

        if (cr_type == 2) {
            // Update M_max_weigths

            // for vertex a
            if (size_M_max_weigths[a] == 0) {
                // no edges for vertex a stored yet
                M_max_weigths[a][0] = w;
                M_max_weigths_v[a][0] = b;
                size_M_max_weigths[a]++;
            } else {
                // check and remove edge a to b if it is in M_max_weigths,
                max_k_1 = size_M_max_weigths[a] - 1;
                j = max_k_1;
                while (j >= 0 && b != M_max_weigths_v[a][j])
                    j--;
                if (j >= 0) {
                    for (int i = j; i < max_k_1; i++) {
                        M_max_weigths[a][i] = M_max_weigths[a][i + 1];
                        M_max_weigths_v[a][i] = M_max_weigths_v[a][i + 1];
                    }
                    M_max_weigths[a][max_k_1] = 0.0;
                    M_max_weigths_v[a][max_k_1] = -1;
                    size_M_max_weigths[a]--;
                }
                // add edge a to b if w is among the maximum weights
                j = max_k - 1;
                while (j >= 0 && w > M_max_weigths[a][j]) {
                    if (j > 0) {
                        M_max_weigths[a][j] = M_max_weigths[a][j - 1];
                        M_max_weigths_v[a][j] = M_max_weigths_v[a][j - 1];
                    }
                    j--;
                }
                if (j < max_k - 1) {
                    M_max_weigths[a][j + 1] = w;
                    M_max_weigths_v[a][j + 1] = b;
                    if (size_M_max_weigths[a] < max_k)
                        size_M_max_weigths[a]++;
                }
            }

            // for vertex b
            if (size_M_max_weigths[b] == 0) {
                // no edges for vertex b stored yet
                M_max_weigths[b][0] = w;
                M_max_weigths_v[b][0] = a;
                size_M_max_weigths[b]++;
            } else {
                // check and remove edge b to a if it is in M_max_weigths,
                max_k_1 = size_M_max_weigths[b] - 1;
                j = max_k_1;
                while (j >= 0 && b != M_max_weigths_v[b][j])
                    j--;
                if (j >= 0) {
                    for (int i = j; i < max_k_1; i++) {
                        M_max_weigths[b][i] = M_max_weigths[b][i + 1];
                        M_max_weigths_v[b][i] = M_max_weigths_v[b][i + 1];
                    }
                    M_max_weigths[b][max_k_1] = 0.0;
                    M_max_weigths_v[b][max_k_1] = -1;
                    size_M_max_weigths[b]--;
                }
                // add edge b to a if w is among the maximum weights
                j = max_k - 1;
                while (j >= 0 && w > M_max_weigths[b][j]) {
                    if (j > 0) {
                        M_max_weigths[b][j] = M_max_weigths[b][j - 1];
                        M_max_weigths_v[b][j] = M_max_weigths_v[b][j - 1];
                    }
                    j--;
                }
                if (j < max_k - 1) {
                    M_max_weigths[b][j + 1] = w;
                    M_max_weigths_v[b][j + 1] = a;
                    if (size_M_max_weigths[b] < max_k)
                        size_M_max_weigths[b]++;
                }
            }
        }
    }
}
