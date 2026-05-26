#include <iostream>
#include "../parameters/parameters.h"
#include "../core/Simulador.h"
using namespace std;

double *aloc_esn_parametros() {
    reservoir_activations_steps = new double *[nsteps];
    output_activations_steps = new double *[nsteps];
    for (int i = 0; i < nsteps; i++) {
        reservoir_activations_steps[i] = new double[reservoir_size];
        output_activations_steps[i] = new double[n_out];
    }
    double *acoes = new double[nsteps];
    return acoes;
}

void desaloc_esn_parametros(double *acoes) {
    for (int i = 0; i < nsteps; ++i) {
        delete[] reservoir_activations_steps[i];
        delete[] output_activations_steps[i];
    }
    delete[] reservoir_activations_steps;
    delete[] output_activations_steps;
    delete[] acoes;
}

double calcFitness(alelo *indiv) {
    if (stop_flag == 0)
        nfeval++;
    if (stop_cr == 1) {
        if (nfeval >= max_nfeval)
            stop_flag = 1;
    }

    double Fitness = 0;
    double *out;
    double *in10;
    double *in30;
    Simulador *simulador = new Simulador(200, 120);
    //variaveis
    int memory = 10;
    double alpha = 0.07;
    double prevRd[memory][input_size];

    for (int i = 0; i < memory; i++)
        for (int j = 0; j < input_size; j++)
            prevRd[i][j] = -1;

    //Pesos do repositorio
    esn->setWout(indiv);
    esn->clean_z();

    //variaveis para entender o resultado
    int ganhouDireto = 0;
    int ganhouProbMem = 0;
    int perdeuBeta = 0;

    int n0 = 0;
    int n1 = 0;
    int n2 = 0;
    int n3 = 0;
    double *acoes = aloc_esn_parametros();
    st_pos = 0; //para salvar as posicoes (300 ou 1800 passos)
    for (int step = 0; step < nsteps; step++) {
        in10 = simulador->readSensor(10);
        in30 = simulador->readSensor(30);

        double *in = new double[input_size];
        for (int j = 0; j < (input_size / 2); j++) {
            in[j] = in10[j];
            in[j + (input_size / 2)] = in30[j];
        }


        int sum_in = 0;
        for (int i = 0; i < input_size; i++) sum_in += in[i];

        out = new double[n_out];

        esn->move(in, out, step);

        //Define qual movimento vai ser executado (movimento correspondete a maior saida)
        int action = 0;

        for (int i = 1; i < n_out; i++) {
            if (out[i] > out[action]) {
                action = i;
            }
        }

        delete [] out;

        simulador->execute(action, 10, acoes, step);

        //SWITCH
        switch (action) {
            case 0:
                /** Bloco Rotacionar 45° **/
                n0++;
                break;

            case 1:
                /** Bloco Rotacionar -45° **/
                n1++;
                break;

            case 2:
                /** Bloco Rotacionar 90° **/
                n2++;
                break;

            case 3:
                /** Mover para frente 10cm	 M = 1	**/
                n3++;
                //penalizado por passar em lugares ja visitados
                int equal;
                for (int i = 0; i < memory; i++) {
                    //para comecar do mais recente
                    int m = (step % memory) - 1 - i;
                    if (m < 0) m = memory + m;

                    equal = 1;
                    for (int s = 0; s < input_size; s++) {
                        if (prevRd[m][s] != in[s]) {
                            equal = 0;
                            break;
                        }
                    }
                    if (equal) {
                        double prob;
                        int m_linha = (memory - (step % memory) + m) % memory;

                        prob = 1 - 0.9 / (memory - m_linha);
                        double r = rand() / (float) RAND_MAX;
                        if (r < prob) {
                            Fitness++;
                            ganhouProbMem++;
                        }
                        break;
                    }
                }
                //recompensado por andar pra frente
                if (!equal) {
                    Fitness++;
                    ganhouDireto++;
                }
                break;
        } //switch

        //memoria do rato - n(memory) ultimas leituras dos sensores (n passos)
        for (int k = 0; k < input_size; k++)
            prevRd[step % memory][k] = in[k];

        //srand(time(NULL));
        double z;

        z = rand() / (float) RAND_MAX;
        if (z < alpha / (sum_in + 1)) {
            Fitness -= beta;
            perdeuBeta++;
        }

        delete [] in;
        delete [] in10;
        delete [] in30;
    }
    delete simulador;

    //para as posicoes e o numero de passos pra frente
    double *auxX;
    double *auxY;

    if (Fitness > bestFitness) {
        bestFitness = Fitness;
        //passando os valores do individuo anterior para os aux
        auxX = bestX;
        auxY = bestY;

        //passando os valores do individuo atual para as respectivas variaveis
        bestX = pX;
        bestY = pY;

        pX = auxX;
        pY = auxY;

        nRot45 = n0;
        nRotInv45 = n1;
        nRot90 = n2;
        nForward = n3;

        gDireto = ganhouDireto;
        gProbMem = ganhouProbMem;
        pBeta = perdeuBeta;

        // Atualizar as ativações globais para o melhor fitness
        for (int step = 0; step < nsteps; step++) {
            bestAcoes[step] = acoes[step];
            for (int i = 0; i < reservoir_size; i++) {
                best_reservoir_activations_steps[step][i] = reservoir_activations_steps[step][i];
            }
            for (int i = 0; i < n_out; i++) {
                best_output_activations_steps[step][i] = output_activations_steps[step][i];
            }
        }
    }

    // Desalocar matrizes de ativações
    desaloc_esn_parametros(acoes);

    return Fitness / (double) nsteps;
}
