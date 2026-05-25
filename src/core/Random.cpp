#include "Random.h"
#include "nr_ran.h"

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