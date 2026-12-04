// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/generate/Matrix.cpp
// Matrix.


#include <iostream>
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

TannerMatrix::TannerMatrix(const size_t width, const size_t height)
    : width(width), height(height)
{}

Matrix ToMatrix(const SparseMatrix& matrix)
{
    Matrix result(matrix.width, matrix.height);
    for (const size_t location : matrix.data)
        result.Set(location);
    return result;
}

TannerMatrix ToTannerMatrix(const SparseMatrix& matrix)
{
    TannerMatrix result(matrix.width, matrix.height);

    result.cn2vn_offsets.resize(matrix.height + 1);
    result.vn2cn_offsets.resize(matrix.width + 1);

    std::vector<size_t> vn_number(matrix.width);

    for (size_t cn = 0; cn < matrix.index.size() - 1; cn++)
        for (size_t index = matrix.index[cn]; index < matrix.index[cn + 1]; index++)
        {
            const size_t vn_location = matrix.data[index] - cn * matrix.width;
            vn_number[vn_location] ++;
        }

    result.vn2cn_offsets[0] = 0;
    for (size_t i = 0; i < result.vn2cn_offsets.size() - 1; i++)
    {
        result.vn2cn_offsets[i + 1] = vn_number[i] + result.vn2cn_offsets[i];
        vn_number[i] = result.vn2cn_offsets[i];
    }

    result.cn2vn_edges.reserve(matrix.data.size());
    result.vn2cn_edges.resize(matrix.data.size());

    for (size_t cn = 0; cn < matrix.index.size() - 1; cn++)
    {
        for (size_t index = matrix.index[cn]; index < matrix.index[cn + 1]; index++)
        {
            const size_t vn_location = matrix.data[index] - cn * matrix.width;
            result.cn2vn_edges.push_back(vn_location);
            result.vn2cn_edges[vn_number[vn_location]++] = cn;
        }
        result.cn2vn_offsets[cn + 1] = result.cn2vn_edges.size();
    }

    { //TEST
        std::cout << std::format("CN2VN {} VN2CN {}", result.cn2vn_edges, result.vn2cn_edges) << std::endl;
    }

    return result;
}
