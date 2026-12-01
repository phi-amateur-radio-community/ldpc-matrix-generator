// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/generate/random/SeedRequest.hpp
// Header for SeedRequest.


#pragma once

#include <random>

struct SeedRequest
{
    std::uint64_t* seed;
    std::condition_variable* cv;
};
