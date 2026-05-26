#ifndef ESN_AG_DEWLL_RATOVIRTUAL_RANDOM_H
#define ESN_AG_DEWLL_RATOVIRTUAL_RANDOM_H

#define RAN0 0
#define RAN1 1
#define RAN2 2

class Random {
private:
    long *idum; //random seed.
    long double (*ran)(long *idum); //pointer to the random function.
    bool hasNextGaussian; //true if there is a next gaussian value defined.
    float nextNextGaussian; //next gaussian value defined if there is one.

public:
    Random(int function, long seed);

    ~Random();

    long double nextFloat(long double min, long double max);

    long double nextFloat();

    long double nextGaussian(long double m, long double sd);
};


#endif //ESN_AG_DEWLL_RATOVIRTUAL_RANDOM_H
