// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/Main.cpp
// Entrypoint for LDPC Matrix Generator.

#include <iostream>
#include <ctrlc/CtrlC.hpp>

#include <self/log/Logger.hpp>
#include <self/generate/GeneratorManagerThread.hpp>
#include <self/thread/WorkerThread.hpp>
#include <self/conf/Config.hpp>

#include <self/generate/Matrix.hpp>
#include <self/generate/method/LowerTriangular.hpp>

int main(const int argc, char* argv[])
{
    Logger::InitLogger();
    CtrlC::Init();

    std::string path;
    if (argc <= 1) path = "config.toml";
    else path = argv[1];
    Config config(path);

    spdlog::set_level(config.general.log_level);

    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator.");

    uint64_t seed = config.general.seed;
    LOG_INFO(logger, "Running seed: {}", seed);

    BlockingQueue<SeedRequest> seed_requests;
    BlockingQueue<RecordRequest> record_requests;

    LOG_DEBUG(logger, "Queue initialized");

    GeneratorManagerThread generator(config, seed_requests);
    std::jthread generatorThread(&GeneratorManagerThread::Run, &generator);
    LOG_DEBUG(logger, "Generator thread started");

    std::vector<WorkerThread> workers;
    workers.reserve(config.general.workers);

    for (size_t i = 0; i < config.general.workers; i++)
        workers.emplace_back(i, seed_requests, record_requests);

    std::vector<std::jthread> worker_threads;
    worker_threads.reserve(workers.size());

    for (WorkerThread& thread : workers)
        worker_threads.emplace_back(&WorkerThread::Run, thread);
    LOG_DEBUG(logger, "Worker threads started");

    {// Test
        SparseMatrix matrix{config.ldpc.width, config.ldpc.height};
        std::mt19937_64 rng(1);
        LowerTriangular::Fill(matrix, rng);
        LOG_DEBUG(logger, "Get Matrix: \n{}", matrix);
    }

    CtrlC::Wait();
    LOG_INFO(logger, "Prepare to exit");

    for (std::jthread& worker_thread : worker_threads)
        worker_thread.request_stop();
    LOG_DEBUG(logger, "Worker thread be requested stop");

    for (std::jthread& worker_thread : worker_threads)
        worker_thread.join();
    LOG_INFO(logger, "Worker thread stopped");

    seed_requests.Close();
    record_requests.Close();
    LOG_INFO(logger, "Queue stopped");

    return 0;
}
