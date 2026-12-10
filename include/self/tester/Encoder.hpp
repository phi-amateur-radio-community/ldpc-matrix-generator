// =======================================================================
// Copyright (c) 2026 PhiARC Inc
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

    std::vector<uint64_t>& GetCode();
    void Encode();

    void EncodeStep();

private:
    const SparseMatrix& matrix_;
    std::vector<uint64_t> code_;
};
