// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/Main.cpp
// Entrypoint for LDPC Matrix Generator.

#include <self/logger/Logger.hpp>

int main(const int argc, char* argv[])
{
    Logger::InitLogger();
    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator.");
    return 0;
}
