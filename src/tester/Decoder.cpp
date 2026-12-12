// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/tester/Decoder.cpp
// LDPC decoder.


#include <self/tester/Decoder.hpp>

LdpcDecoder::LdpcDecoder(const SparseMatrix& matrix, const double sigma, const double alpha)
    : decoder_matrix_(ToTannerMatrix(matrix))
    , encoder_matrix_(matrix)
    , frac_sigma_2_(1 / (sigma * sigma))
    , alpha_(alpha)
    , check_nodes_(decoder_matrix_.height)
{}

std::vector<bool> LdpcDecoder::GetCode() const
{
    std::vector<bool> code;
    code.reserve(llr_->size());

    for (const double& signal : *llr_)
        code.push_back(signal < 0);

    return code;
}

void LdpcDecoder::Load(std::vector<double>& signal)
{
    llr_ = &signal;
    for (double& llr : *llr_)
        llr = 2 * llr * frac_sigma_2_;
}

bool LdpcDecoder::Decode(const size_t max)
{
    std::ranges::fill(check_nodes_, 0);
    size_t count = 0;
    while (count++ < max)
    {
        if (Check()) return true;
        DecodeStep();
    }
    return false;
}

void LdpcDecoder::DecodeStep()
{
    for (size_t cn = 0; cn < check_nodes_.size(); cn++)
    {
        bool sign = false;
        double min = std::numeric_limits<double>::max();
        for (size_t index = decoder_matrix_.check_to_variable.offsets[cn]; index < decoder_matrix_.check_to_variable.offsets[cn + 1]; index++)
        {
            const double value = (*llr_)[decoder_matrix_.check_to_variable.neighbors[index]] - check_nodes_[cn];
            sign ^= value < 0;
            min = std::min(min, std::abs(value));
        }
        check_nodes_[cn] = alpha_ * (sign ? -min : min) - check_nodes_[cn];
    }

    for (size_t vn = 0; vn < decoder_matrix_.width; vn++)
        for (size_t index = decoder_matrix_.variable_to_check.offsets[vn]; index < decoder_matrix_.variable_to_check.offsets[vn + 1]; index++)
            (*llr_)[vn] += check_nodes_[decoder_matrix_.variable_to_check.neighbors[index]];
}

bool LdpcDecoder::Check() const
{
    std::vector<bool> code = GetCode();

    for (size_t cn = 0; cn < check_nodes_.size(); cn++)
    {
        bool sign = false;
        for (size_t index = decoder_matrix_.check_to_variable.offsets[cn]; index < decoder_matrix_.check_to_variable.offsets[cn + 1]; index++)
            sign ^= code[decoder_matrix_.check_to_variable.neighbors[index]];
        if (sign) return false;
    }

    return true;
}
