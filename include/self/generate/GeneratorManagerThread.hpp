// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/generate/GeneratorManagerThread.hpp
// Header for generator manager thread.


#pragma once

#include <random>

#include <self/util/Queue.hpp>
#include <self/generate/random/SeedRequest.hpp>
#include <self/log/Logger.hpp>

class GeneratorManagerThread
{
public:
    GeneratorManagerThread(uint64_t seed, BlockingQueue<SeedRequest>& requests);

    void Run();

    size_t GetMatrixGenerateSeed(uint64_t& seed);

private:
    std::mt19937_64 rng_;
    size_t index_ = 0;
    BlockingQueue<SeedRequest>& requests_;
    ThreadLogger logger_;
};
