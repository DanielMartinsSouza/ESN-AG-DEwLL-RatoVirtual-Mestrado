#ifndef ESN_AG_DEWLL_RATOVIRTUAL_ESTVIG2_H
#define ESN_AG_DEWLL_RATOVIRTUAL_ESTVIG2_H
#include <iostream>
#include <list>

using namespace std;

class estVIG2 {
private:
    int N; // Number of decision variables
    double CR; // crossover probability
    int LL_f; // Linkage learning (LL_f=1)
    int cr_type; // type of crossover
    int max_k; // Maximum number of edges stored for each vertex for VIntX
    int max_k_cr; // Maximum number of edges used for each vertex for VIntX in Grec
    int **M_max_weigths_v; // Vertex Matrix with the (sorted) max_k maximum weights for each vertex
    double **M_max_weigths; // Weight Matrix with the (sorted) max_k maximum weights for each vertex
    int *size_M_max_weigths; // Number of edges stored for each vertex for VIntX
    typedef struct {
        int size; // number of vertices in the recombining component
        list<int> var_id; // List that indicates variables in each component
    } recomb_comp; // recombining components for VIntX

public:
    estVIG2(int N, double CR, int LL_f, int cr_type_f);

    ~estVIG2(void);

    void save(double **Madj_s, const double *weightVert_s, int ll_type, int m_type, int c_type, string dirDE) const;

    void VIntCrossover_DE(double *parent1, double *parent2, double *offspring);

    void GbinX(double *parent1, double *parent2, double *offspring);

    void wVert(int a, double w);

    void addEdge(int a, int b, double w);

    double max_weightVert; // maximum (found) for vertex weight
    int n_edges_eVIG; // number of edges in the eVIG
    double sum_weightEdge; // sum for all edge weights
    double **Madj; // Adjacency Matrix (2-variable interaction)
    double max_weightEdge; // maximum (found) for edge weight
    double *weightVert; // Vector with the weights of the vertices (variable importance)
    long int n_cross, n_comp_avg, max_size_avg;
    // statistics to compute average number of components (greater than 1) and maximum component size
};


#endif //ESN_AG_DEWLL_RATOVIRTUAL_ESTVIG2_H
