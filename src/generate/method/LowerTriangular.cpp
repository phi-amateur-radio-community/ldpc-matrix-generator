// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/generate/method/LowerTriangular.cpp
// Generate LowerTriangular Matrix.


#include <self/generate/method/LowerTriangular.hpp>

void LowerTriangular::Init(GaussianWeight& weight)
{
    g_lower_triangular_weight = &weight;
}

void LowerTriangular::Fill(SparseMatrix& matrix, std::mt19937_64& rng)
{
    matrix.adjacency_list.offsets.push_back(0);
    for (size_t row_number = 0; row_number < matrix.height; row_number++)
    {
        const size_t start = row_number * matrix.width;
        const size_t length = matrix.width + row_number + 1 - matrix.height;
        const size_t count = std::ranges::min(
            length,
            g_lower_triangular_weight->Generate(rng)
        );

        matrix.adjacency_list.neighbors.reserve(matrix.adjacency_list.neighbors.size() + count);

        matrix.adjacency_list.neighbors.push_back(length - 1);

        std::vector<size_t> indexes(length);
        for (size_t i = 0; i < length; i++)
            indexes[i] = i + start;

        for (size_t iteration_count = 1; iteration_count < count; iteration_count++)
        {
            std::uniform_int_distribution<size_t> distribution(0, length - iteration_count);
            const size_t location = distribution(rng);
            matrix.adjacency_list.neighbors.push_back(indexes[location] - start);

            indexes[location] = indexes.back();
            indexes.pop_back();
        }

        matrix.adjacency_list.offsets.push_back(matrix.adjacency_list.neighbors.size());
    }
}
