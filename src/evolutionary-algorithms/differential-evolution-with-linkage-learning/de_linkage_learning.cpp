#include <cmath>
#include <iostream>
#include "../../parameters/parameters.h"
using namespace std;

double LinkageLearning(alelo *x, alelo *parent, estVIG2 *eVIG_instance, double fx) {
    int i, g, h;
    double df, dxg, dxh, dxgh, fxnew;
    individuo xg, xh, xgh;

    // Selecting index g
    g = random_int(0, lcrom - 1);
    dxg = fabs(x[g] - parent[g]);
    for (i = 0; dxg <= EPS2 && i < lcrom; i++) {
        g = (g + 1) % lcrom;
        dxg = fabs(x[g] - parent[g]);
    }
    if (i == lcrom)
        return fx;

    // Selecting index h
    h = g;
    while (h == g)
        h = random_int(0, lcrom - 1);
    dxh = fabs(x[h] - parent[h]);
    for (i = 0; dxh <= EPS2 && i < lcrom; i++) {
        h = (h + 1) % lcrom;
        if (h == g) {
            h = (h + 1) % lcrom;
            i++;
        }
        dxh = fabs(x[h] - parent[h]);
    }
    if (i >= lcrom)
        return fx;

    xg.cromossomo = aloc_vectord(lcrom); // individal xg
    xh.cromossomo = aloc_vectord(lcrom); // individual xh
    xgh.cromossomo = aloc_vectord(lcrom); // individual xgh
    for (int gene = 0; gene < lcrom; gene++) {
        xg.cromossomo[gene] = x[gene];
        xh.cromossomo[gene] = x[gene];
        xgh.cromossomo[gene] = x[gene];
    }

    // Individual xg: individual x with mutation in x[g]
    xg.cromossomo[g] = parent[g];
    xg.fitness = calcFitness(xg.cromossomo);
    if (stop_flag == 1) {
        delete [] xg.cromossomo;
        delete [] xh.cromossomo;
        delete [] xgh.cromossomo;
        return fx;
    }
    // Variable importance for variable g
    df = fabs(xg.fitness - fx);
    if (df > EPS4)
        eVIG_instance->wVert(g, df / dxg); // updating weight of vertex g (importance of variable g)

    // Individual xh: individual x with mutation in x[h]
    xh.cromossomo[h] = parent[h];
    xh.fitness = calcFitness(xh.cromossomo);
    if (stop_flag == 1) {
        delete [] xg.cromossomo;
        delete [] xh.cromossomo;
        delete [] xgh.cromossomo;
        return fx;
    }
    // Variable importance for variable h
    df = fabs(xh.fitness - fx);
    if (df > EPS4)
        eVIG_instance->wVert(g, df / dxh); // updating weight of vertex h (importance of variable h)

    // Individual xhg: individual x with mutation in x[h] and x[g]
    xgh.cromossomo[g] = parent[g];
    xgh.cromossomo[h] = parent[h];
    xgh.fitness = calcFitness(xgh.cromossomo);
    if (stop_flag == 1) {
        delete [] xg.cromossomo;
        delete [] xh.cromossomo;
        delete [] xgh.cromossomo;
        return fx;
    }
    // Variable interaction
    df = fabs(xgh.fitness - xh.fitness - xg.fitness + fx);
    if (df > EPS4) {
        // df changed because variables g and h interact
        // Variable interaction for variables g and h
        dxgh = sqrt(dxg * dxg + dxh * dxh); // Euclidean distance (size of the difference vector)

        eVIG_instance->addEdge(g, h, df / dxgh);
        // adding edge (g,h) to eVIG if the edge does not exist; otherwise, update the weight of the edge
        // Variable importance for variable H
        df = fabs(xgh.fitness - xg.fitness);
        if (df > EPS4)
            eVIG_instance->wVert(h, df / dxh); // updating weight of vertex h (importance of variable h)
        // Variable importance for variable g
        df = fabs(xgh.fitness - xh.fitness);
        if (df > EPS4)
            eVIG_instance->wVert(g, df / dxg); // updating weight of vertex g (importance of variable g)
    }

    // Updating individual x
    if (xgh.fitness > xh.fitness && xgh.fitness > xg.fitness && xgh.fitness > fx) {
        // best individual: xgh
        x[g] = xgh.cromossomo[g];
        x[h] = xgh.cromossomo[h];
        fxnew = xgh.fitness;
    } else if (xg.fitness > xh.fitness && xg.fitness > fx) {
        // best individual: xg
        x[g] = xg.cromossomo[g];
        fxnew = xg.fitness;
    } else if (xh.fitness > fx) {
        // best individual: xh
        x[h] = xh.cromossomo[h];
        fxnew = xh.fitness;
    } else {
        // best individual: x
        fxnew = fx;
    }

    delete [] xg.cromossomo;
    delete [] xh.cromossomo;
    delete [] xgh.cromossomo;

    return fxnew;
}
