#include "Random.h"
#include <iostream>
#include <cmath>
#include "nr_ran.h"
using namespace std;

Random::Random(const int function, const long seed)
{
    idum = new long;
    *idum = seed;

    hasNextGaussian = false;

    switch (function)
    {
        case RAN0:
            ran = ran0;
            break;
        case RAN1:
            *idum *= (seed > 0) ? -1 : 1; // guarantees idum < 0.
            ran = ran1;
            break;
        case RAN2:
            ran = ran2;
        default: ;
    }
}

Random::~Random()
{
    delete idum;
}

long double Random::nextFloat(long double min, long double max) {
    return  nextFloat() * (max-min) + min;
}

long double Random::nextFloat() {
    return (*ran)(idum);
}

long double Random::nextGaussian(long double m, long double sd) {
    long double x1, x2, w, next;

    if (hasNextGaussian) //use value from previous call
    {
        next = nextNextGaussian;
        hasNextGaussian = false;
    }
    else
    {
        do {
            x1 = 2.0 * nextFloat() - 1.0;
            x2 = 2.0 * nextFloat() - 1.0;
            w = x1 * x1 + x2 * x2;
        } while ( w >= 1.0 || w == 0);

        w = sqrt( (-2.0 * log( w ) ) / w );
        next = x1 * w;
        nextNextGaussian = x2 * w;
        hasNextGaussian = true;
    }

    return( m + next * sd );
}