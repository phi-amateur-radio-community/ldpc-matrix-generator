// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/generate/GeneratorManagerThread.cpp
// Thread for generator manager.


#include <self/generate/GeneratorManagerThread.hpp>

GeneratorManagerThread::GeneratorManagerThread(const uint64_t seed, BlockingQueue<SeedRequest>& requests)
    : rng_(seed)
    , requests_(requests)
    , logger_("Generator")
{}

void GeneratorManagerThread::Run()
{
    LOG_INFO(logger_, "Generator Thread Started");

    SeedRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Seed Request");

        *request.index = GetMatrixGenerateSeed(*request.seed);
        LOG_TRACE(logger_, "Get Seed Request index: {}, seed: {}", *request.index, *request.seed);

        *request.completed = true;

        request.cv->notify_all();
    }

    LOG_INFO(logger_, "Thread Stopped");
}

size_t GeneratorManagerThread::GetMatrixGenerateSeed(uint64_t& seed)
{
    seed = rng_();
    return index_++;
}
