// =======================================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/generate/random/SeedRequest.hpp
// Header for SeedRequest.


#pragma once

struct SeedRequest
{
    std::uint64_t* seed;
    size_t* index;

    bool* completed;

    std::mutex* mutex;
    std::condition_variable_any* cv;
};
