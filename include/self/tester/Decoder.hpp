// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/tester/Encoder.hpp
// Header for LDPC encoder.


#pragma once

#include <self/generate/Matrix.hpp>

class LdpcEncoder
{
public:
    explicit LdpcEncoder(const SparseMatrix& matrix);

    void Load(std::vector<uint64_t>& code);
    void Encode() const;

    void EncodeStep() const;

private:
    const SparseMatrix& matrix_;
    std::vector<uint64_t>* code_ = nullptr;

    static constexpr uint64_t kOnes  = 0xFFFFFFFFFFFFFFFF;
    static constexpr uint64_t kZeros = 0x0000000000000000;
};
