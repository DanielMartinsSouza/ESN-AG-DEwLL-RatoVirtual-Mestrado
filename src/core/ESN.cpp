#include "ESN.h"

#include <cmath>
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

    bool matrizIsZero = true;
    for (i = 0; i < reservoir_size; i++) {
        for (j = 0; j < reservoir_size; j++) {
            if (i == j || random_dou() > sparsity)
                W[i][j] = 0;
            else {
                matrizIsZero = false;
                W[i][j] = (max_W - min_W) * random_dou() + min_W;
            }
        }
    }

    if (matrizIsZero) {
        int targetWeight;
        int targetWeight2;
        int targetNeuron;
        int targetNeuron2;
        do {
            targetWeight = random_int(0, reservoir_size - 1);
            targetNeuron = random_int(0, reservoir_size - 1);
        } while (targetNeuron == targetWeight);
        W[targetNeuron][targetWeight] = (max_W - min_W) * random_dou() + min_W;

        do {
            targetWeight2 = random_int(0, reservoir_size - 1);
            targetNeuron2 = random_int(0, reservoir_size - 1);
        } while (targetNeuron2 == targetWeight2 || (targetNeuron == targetNeuron2 && targetWeight == targetWeight2));
        W[targetNeuron2][targetWeight2] = (max_W - min_W) * random_dou() + min_W;
    }

    spectral_radius = largEig(W, reservoir_size, reservoir_size);

    // 3. Normalização

    if (spectral_radius > 0)
    {
        for (i = 0; i < reservoir_size; i++)
        {
            for (j = 0; j < reservoir_size; j++)
            {
                W[i][j] = spectral_radius_d * W[i][j] / spectral_radius;
            }
        }
    }
    else
    {
        cout << "Raio Espectral igual à 0" << endl
            << "Não fazemos nada (deixa como está) ou, se preferir, reinicia os pesos." << endl
            << "Como já alocamos com zero (passo 1), não vai ter lixo de memória."
            << endl;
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

void ESN::clean_z() {
    for (int i = 0; i < reservoir_size; i++) {
        z_old[i] = 0;
    }
}

void ESN::move(double *in, double *out, int step) {
    double *z;

    z = aloc_vectord(reservoir_size);

    output(in, z, out, step);

    delete [] z;
}

void ESN::output(double *u, double *z, double *y, int step) {
    int i, j;
    double sum_u;

    // Activation of the neurons in the hidden layer 1 (reservoir)
    for (i = 0; i < reservoir_size; i++) {
        sum_u = res_neurons[i].bias;
        for (j = 0; j < input_size; j++)
            sum_u = sum_u + u[j] * W_in[i][j];
        for (j = 0; j < reservoir_size; j++)
            sum_u = sum_u + z_old[j] * W[i][j];
        z[i] = tanh(1.0 * sum_u); // Tangent hiperbolic with half-slope a=2
        reservoir_activations_steps[step][i] = z[i];
    }

    for (i = 0; i < reservoir_size; i++) {
        z_old[i] = z[i];
    }

    // Activation of the output units
    for (i = 0; i < n_out; i++) {
        sum_u = out_neurons[i].bias;
        //duvida: tem que escalar W_out?
        for (j = 0; j < reservoir_size; j++)
            sum_u = sum_u + z[j] * W_out[i][j];
        y[i] = sum_u;
        output_activations_steps[step][i] = y[i];
    }
}
