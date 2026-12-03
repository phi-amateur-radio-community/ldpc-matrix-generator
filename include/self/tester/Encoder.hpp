// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/tester/Encoder.hpp
// Header for LDPC encoder.


#pragma once

#include <self/generate/Matrix.hpp>

namespace TestData
{
    extern std::vector<uint64_t> data;

    void Init(uint64_t seed, size_t length);
}

class LdpcEncoder
{
public:
    LdpcEncoder(const SparseMatrix& matrix);

    void Load(std::vector<uint64_t>& code);
    void Encode() const;

    void EncodeStep() const;

private:
    const SparseMatrix& matrix_;
    std::vector<uint64_t>* code_ = nullptr;

    static constexpr uint64_t kOnes  = 0xFFFFFFFFFFFFFFFF;
    static constexpr uint64_t kZeros = 0x0000000000000000;
};
