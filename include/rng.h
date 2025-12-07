#ifndef THE_MACHINE_RNG_H
#define THE_MACHINE_RNG_H

#include <random>

class RNG
{
public:
    RNG()
        : gen(rd())
    {
    }

    // Returns a random integer in [0, num_symbols - 1]
    int random_symbol_index(const int num_symbols);

    // Returns a random index based on the provided weights
    int random_weighted_index(const std::vector<float>& weights);


private:
    std::random_device rd;
    std::mt19937 gen;
};

#endif //THE_MACHINE_RNG_H