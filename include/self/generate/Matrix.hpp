// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/generate/Matrix.hpp
// Header for matrix.


#pragma once

#include <cstdint>
#include <vector>
#include <self/util/AdjacencyList.hpp>

struct OffsetLocation
{
    size_t index;
    size_t offset;
};

namespace MatrixUtil
{
    size_t GetLocation(size_t width, size_t row, size_t column);
    OffsetLocation GetOffset(size_t location);
    OffsetLocation GetOffset(size_t width, size_t row, size_t column);
}

struct Matrix
{
    std::vector<uint64_t> data;
    size_t width;
    size_t height;

    Matrix(size_t width, size_t height);

    [[nodiscard]] bool Get(size_t location) const;
    [[nodiscard]] bool Get(size_t row, size_t column) const;
    void Set(size_t location);
    void Set(size_t row, size_t column);
};

struct SparseMatrix
{
    AdjacencyList adjacency_list;
    size_t width;
    size_t height;

    SparseMatrix(size_t width, size_t height);
};

struct TannerMatrix
{
    std::vector<size_t> vn2cn_edges;
    std::vector<size_t> vn2cn_offsets;

    std::vector<size_t> cn2vn_edges;
    std::vector<size_t> cn2vn_offsets;

    size_t width;
    size_t height;

    TannerMatrix(size_t width, size_t height);
};

Matrix ToMatrix(const SparseMatrix& matrix);
TannerMatrix ToTannerMatrix(const SparseMatrix& matrix);

#include <self/generate/MatrixFormatter.tpp>
