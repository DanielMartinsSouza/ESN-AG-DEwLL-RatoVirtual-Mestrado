#ifndef ESN_AG_DEWLL_RATOVIRTUAL_ESN_H
#define ESN_AG_DEWLL_RATOVIRTUAL_ESN_H


class ESN {
private:
    double **W_in;
    double **W;
    double **W_out;
    double *z_old;
    int reservoir_size; //number of neurons in the reservoir
    double sparsity; //percent of nonzero elements in W
    double spectral_radius_d; //maximal absolute eigenvalue of W (it scales W)
    int n_out; //number of neurons in the output layer
    int input_size; //size of the input
    int n_examples; //
    int n_stab; // number of interations for the stabilizing period

    typedef struct {
        double bias; // bias
    } neuron;

    neuron *res_neurons; // neurons in reservoir
    neuron *out_neurons; // neurons in output layer
    void weights_init();

public:
    ESN(int reservoir_size, double sparsity, double spectral_radius_d, int n_out, int input_size, int n_examples,
        int n_stab, int seed);

    ~ESN();

    void save_ESN_weight_init(int &i, int &j, double spectral_radius);

    void setWout(const double *weight) const;

    void clean_z();

    void move(double *in, double *out, int step);

    void output(double *u, double *z, double *y, int step);
};


#endif //ESN_AG_DEWLL_RATOVIRTUAL_ESN_H
