// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/conf/Config.hpp
// Header for configure.


#pragma once

#include <filesystem>
#include <spdlog/spdlog.h>

struct Config
{
    struct General
    {
        spdlog::level::level_enum log_level;
        size_t workers;
        uint64_t seed;
    };

    struct Ldpc
    {
        size_t check;
        size_t data;
        double row_width;
        double sigma;

        size_t width;
        size_t height;
    };

    General general{};
    Ldpc ldpc{};

    explicit Config(const std::string_view& log_path);
};
