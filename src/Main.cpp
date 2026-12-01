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
    CtrlC::Init();

    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator.");

    uint64_t seed;
    if (argc == 0) seed = std::random_device{}();
    else seed = std::stoul(argv[0], nullptr, 16);
    LOG_INFO(logger, "Running seed: {}", seed);

    BlockingQueue<SeedRequest> seed_requests;

    GeneratorThread generator(seed, seed_requests);
    std::jthread generatorThread(&GeneratorThread::Run, &generator);

    CtrlC::Wait();

    seed_requests.Close();

    return 0;
}
