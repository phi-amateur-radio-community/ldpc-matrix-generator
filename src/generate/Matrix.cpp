// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/generate/Matrix.cpp
// Matrix.


#include <self/generate/Matrix.hpp>

namespace MatrixUtil
{
    size_t GetLocation(const size_t width, const size_t row, const size_t column)
    {
        return row * width + column;
    }

    OffsetLocation GetOffset(const size_t location)
    {
        return OffsetLocation {
            .index = location >> 6,
            .offset = location & 63
        };
    }

    OffsetLocation GetOffset(const size_t width, const size_t row, const size_t column)
    {
        const size_t location = GetLocation(width, row, column);
        return OffsetLocation {
            .index = location >> 6,
            .offset = location & 63
        };
    }

}

Matrix::Matrix(const size_t width, const size_t height)
    : width(width), height(height)
{
    auto [index, offset] = MatrixUtil::GetOffset(width, height, width);

    data = std::vector<uint64_t>(index + 1);
}

bool Matrix::Get(const size_t location) const
{
    auto [index, offset] = MatrixUtil::GetOffset(location);

    return (data[index] >> offset) & uint64_t{1};
}

bool Matrix::Get(const size_t row, const size_t column) const
{
    auto [index, offset] = MatrixUtil::GetOffset(width, row, column);

    return (data[index] >> offset) & uint64_t{1};
}

void Matrix::Set(const size_t location)
{
    auto [index, offset] = MatrixUtil::GetOffset(location);

    data[index] = data[index] | (uint64_t{1} << offset);
}

void Matrix::Set(const size_t row, const size_t column)
{
    auto [index, offset] = MatrixUtil::GetOffset(width, row, column);

    data[index] = data[index] | (uint64_t{1} << offset);
}

SparseMatrix::SparseMatrix(const size_t width, const size_t height)
    : width(width), height(height)
{}

Matrix ToMatrix(const SparseMatrix& matrix)
{
    Matrix result(matrix.width, matrix.height);
    for (const size_t location : matrix.data)
        result.Set(location);
    return result;
}
