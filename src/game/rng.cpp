#include "rng.h"

int RNG::random_symbol_index(const int num_symbols)
{
    if (num_symbols <= 0)
    {
        return 0;
    }
    std::uniform_int_distribution dist(0, num_symbols - 1);
    return dist(gen);
}

int RNG::random_weighted_index(const std::vector<float>& weights)
{
    if (weights.empty())
    {
        return 0;
    }

    float total = 0.0f;
    for (float w : weights)
    {
        if (w > 0.0f)
        {
            total += w;
        }
    }

    if (total <= 0.0f)
    {
        // all weights are zero/negative: fallback to uniform
        return random_symbol_index(static_cast<int>(weights.size()));
    }

    std::uniform_real_distribution<float> dist(0.0f, total);
    float r = dist(gen);

    float accum = 0.0f;
    for (int i = 0; i < static_cast<int>(weights.size()); ++i)
    {
        float w = std::max(weights[i], 0.0f);
        accum += w;
        if (r <= accum)
        {
            return i;
        }
    }

    // numerical edge-case: return last index
    return static_cast<int>(weights.size()) - 1;
}