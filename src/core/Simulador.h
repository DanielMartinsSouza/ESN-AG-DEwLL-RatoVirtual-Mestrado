#ifndef ESN_AG_DEWLL_RATOVIRTUAL_SIMULADOR_H
#define ESN_AG_DEWLL_RATOVIRTUAL_SIMULADOR_H

#include "../parameters/parameters.h"

#define PI 3.14159265

class Simulador {
private:
    int sensor(int dist, int ang);

    double tamX; // tamanho do tabladoo eixo x
    double tamY; // tamanho do tabladoo eixo y
    double posX; // posição do centro do robô no eixo x
    double posY; // posição do centro do robô no eixo y
    int ang; // angulo da frente do robô em relação ao eixo x
    int raio; // raio do robô
public:
    Simulador(double tamX, double tamY);

    ~Simulador() = default;

    double *readSensor(int dist);

    bool execute(int action, int i, double *acoes, int step);
};


#endif //ESN_AG_DEWLL_RATOVIRTUAL_SIMULADOR_H
