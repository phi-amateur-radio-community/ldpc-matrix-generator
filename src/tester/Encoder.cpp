// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/tester/Encoder.cpp
// LDPC encoder.


#include <self/tester/Encoder.hpp>

#include <random>

LdpcEncoder::LdpcEncoder(const SparseMatrix& matrix)
    : matrix_(matrix)
{}

void LdpcEncoder::Load(std::vector<uint64_t>& code)
{
    code_ = &code;
}

void LdpcEncoder::Encode() const
{
    while (code_->size() < matrix_.width)
        EncodeStep();
}

void LdpcEncoder::EncodeStep() const
{
    const size_t index_code = code_->size();
    const size_t index_data = code_->size() + matrix_.height - matrix_.width;

    code_->push_back(kZeros);

    for (size_t i = matrix_.index[index_data]; i < matrix_.index[index_data + 1]; i++)
        (*code_)[index_code] ^= (*code_)[matrix_.data[i] - index_data * matrix_.width];

}
