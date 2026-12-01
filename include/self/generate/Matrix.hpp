// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/generate/Matrix.hpp
// Header for matrix.


#pragma once

#include <cstdint>
#include <vector>

struct Matrix
{
    std::vector<uint8_t> data;
    size_t width;
    size_t height;
};

struct SparseMatrix
{
    std::vector<size_t> data;
    size_t width;
    size_t height;

    SparseMatrix(size_t width, size_t height);
};

struct TannerMatrix
{
    std::vector<size_t> index;
    std::vector<size_t> data;
    size_t width;
    size_t height;
};
