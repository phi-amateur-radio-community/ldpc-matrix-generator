// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/Main.cpp
// Entrypoint for LDPC Matrix Generator.

#include <iostream>
#include <ctrlc/CtrlC.hpp>

#include <self/logger/Logger.hpp>
#include <self/generate/GeneratorThread.hpp>

int main(const int argc, char* argv[])
{
    Logger::InitLogger();
    CtrlC::init();

    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator.");

    uint64_t seed;
    if (argc == 0) seed = std::random_device{}();
    else seed = std::stoul(argv[0], nullptr, 16);
    LOG_INFO(logger, "Running seed: {}", seed);

    GeneratorThread generator(seed);

    CtrlC::wait();

    return 0;
}
