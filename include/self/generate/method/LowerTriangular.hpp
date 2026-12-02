// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/generate/method/LowerTriangular.hpp
// Header for generator LowerTriangular Matrix.


#pragma once

#include <random>

#include <self/generate/Matrix.hpp>

namespace LowerTriangular
{
    void Fill(SparseMatrix& matrix, std::mt19937_64& rng);
}
