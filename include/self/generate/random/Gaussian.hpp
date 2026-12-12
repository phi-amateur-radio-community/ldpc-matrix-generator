// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/generate/random/Gaussian.hpp
// Header for Gaussian discrete.


#pragma once

#include <algorithm>
#include <cmath>
#include <random>

class GaussianWeight
{
public:
    GaussianWeight(const double center, const double sigma, const size_t max_weight)
        : distribution_(center, sigma),
          max_weight_(max_weight)
    {}

    size_t Generate(std::mt19937_64& rng) const
    {
        std::normal_distribution<> distribution(distribution_.param());
        const double value = distribution(rng);

        const auto rounded = static_cast<size_t>(std::round(value));

        return std::clamp<size_t>(rounded, 0, max_weight_);
    }

private:
    std::normal_distribution<> distribution_;
    size_t max_weight_;
};
