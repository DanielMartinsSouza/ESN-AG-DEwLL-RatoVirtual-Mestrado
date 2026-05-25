#include <iostream>
#include "Simulador.h"
#include <cmath>

using namespace std;

Simulador::Simulador(double tamX, double tamY) {
    this->tamX = tamX;
    this->tamY = tamY;
    this->raio = 10;
    this->posX = 100;
    this->posY = 60;
    this->ang = 0;
    pX[0] = this->posX;
    pY[0] = this->posY;
}

int Simulador::sensor(int dist, int ang) {
    double anguloRad = ang * PI / 180.0;
    int distancia = dist + raio;

    if (posX + distancia * cos(anguloRad) >= tamX || posX + distancia * cos(anguloRad) <= 0 ||
        posY + distancia * sin(anguloRad) >= tamY || posY + distancia * sin(anguloRad) <= 0)
        return 1;
    return 0;
}

double *Simulador::readSensor(int dist) {
    double *sensores = new double[4];
    sensores[0] = sensor(dist, ang - 45); // direita
    sensores[1] = sensor(dist, ang); // frontal
    sensores[2] = sensor(dist, ang + 45); // esquerda
    sensores[3] = 0; // cima

    return sensores;
} //readSensor

bool Simulador::execute(int acao, int dist, double* acoes, const int step) {
    /*
        *Ação
    1 -- vira 45º
    2 -- vira -45º
    3 -- vira 90º
    4 -- anda p/ frente 10 cm
    */
    switch (acao) {
        case 0:
            /** Bloco Rotacionar 45° **/
            ang = ((int) ang + 45) % 360;
            acoes[step] = 0;
            break;

        case 1:
            /** Bloco Rotacionar -45° **/
            ang = ((int) ang + 315) % 360;
            acoes[step] = 1;
            break;

        case 2:
            /** Bloco Rotacionar 90° **/
            ang = ((int) ang + 90) % 360;
            acoes[step] = 2;
            break;

        case 3:
            if (sensor(dist, ang) == 0) {
                /** Mover para frente 10cm	 M = 1	**/
                posX = posX + dist * cos(ang * PI / 180.0);
                posY = posY + dist * sin(ang * PI / 180.0);
                acoes[step] = 3;
                //vetores com tamanho 300 ou 1800
            } else {
                //return false;
                acoes[step] = 4;

            }
            break;
    } //switch
    st_pos++;
    pX[st_pos] = posX; //st = step
    pY[st_pos] = posY;
    return true;
}
