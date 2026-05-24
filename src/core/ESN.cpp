#include "ESN.h"
#include <iostream>
#include "../parameters/parameters.h"
using namespace std;

ESN::ESN(const int reservoir_size, const double sparsity, const double spectral_radius_d, const int n_out,
         const int input_size, const int n_examples, const int n_stab, const int seed = 10) {
    this->reservoir_size = reservoir_size;
    this->sparsity = sparsity;
    this->input_size = input_size;
    this->n_out = n_out;
    this->n_examples = n_examples;
    this->n_stab = n_stab;
    this->spectral_radius_d = spectral_radius_d;

    W_in = aloc_matrixd(reservoir_size, input_size);
    W = aloc_matrixd(reservoir_size, reservoir_size);
    W_out = aloc_matrixd(n_out, reservoir_size);

    z_old = aloc_vectord(reservoir_size);

    res_neurons = new neuron[reservoir_size];
    out_neurons = new neuron[n_out];


    best_reservoir_activations_steps = new double *[nsteps];
    best_output_activations_steps = new double *[nsteps];
    for (int i = 0; i < nsteps; i++) {
        best_reservoir_activations_steps[i] = new double[reservoir_size];
        best_output_activations_steps[i] = new double[n_out];
    }

    srand(seed);
    weights_init();
}

ESN::~ESN() {
    desaloc_matrixd(W_in, reservoir_size);
    desaloc_matrixd(W, reservoir_size);
    desaloc_matrixd(W_out, n_out);

    delete[] res_neurons;

    delete[] out_neurons;
    delete[] z_old;

    for (int i = 0; i < nsteps; ++i) {
        delete[] best_reservoir_activations_steps[i];
        delete[] best_output_activations_steps[i];
    }
    delete[] best_reservoir_activations_steps;
    delete[] best_output_activations_steps;
}

void ESN::weights_init() {
    int i, j;

    double min_W = -0.6, max_W = -0.6;

    double spectral_radius;


    for (i = 0; i < reservoir_size; i++) {
        res_neurons[i].bias = (max_W - min_W) * random_dou() + min_W; // random number between min_W and max_W

        for (j = 0; j < input_size; j++) {
            W_in[i][j] = (max_W - min_W) * random_dou() + min_W; // random number between min_W and max_W
        }
    }

    int tentativas = 0;

    do {
        for (i = 0; i < reservoir_size; i++) {
            for (j = 0; j < reservoir_size; j++) {
                if (i == j || random_dou() > sparsity) {
                    W[i][j] = 0;
                } else {
                    W[i][j] = (max_W - min_W) * random_dou() + min_W;
                }
            }
        }

        spectral_radius = largEig(W, reservoir_size, reservoir_size);

        tentativas++;

        if (tentativas > 100 && spectral_radius <= 0) {
            sparsity += 0.05;

            tentativas = 0;
        }
    } while (spectral_radius <= 1e-6); // Garante que saiu com um raio válido


    // 3. Normalização

    for (i = 0; i < reservoir_size; i++) {
        for (j = 0; j < reservoir_size; j++) {
            W[i][j] = (spectral_radius_d * W[i][j]) / spectral_radius;
        }
    }
}

void ESN::setWout(const double *weight) const {
    int k = 0;
    for (int i = 0; i < n_out; i++) {
        out_neurons[i].bias = weight[k];
        k++;
        for (int j = 0; j < reservoir_size; j++) {
            W_out[i][j] = weight[k];
            k++;
        }
    }
}
