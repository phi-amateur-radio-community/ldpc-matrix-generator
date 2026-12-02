// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/thread/WorkerThread.cpp
// Thread for worker.


#include <random>
#include <unistd.h>

#include <self/thread/WorkerThread.hpp>

#include "self/generate/method/LowerTriangular.hpp"

WorkerThread::WorkerThread(
    const size_t& number,
    const Config& config,
    BlockingQueue<SeedRequest>& seeds,
    BlockingQueue<RecordRequest>& recorder
)
    : logger_(std::format("Worker {}", number))
    , config_(config)
    , matrix_(config_.ldpc.width, config_.ldpc.height)
    , seeds_(seeds)
    , recorder_(recorder)
{}

void WorkerThread::Run(const std::stop_token& st)
{
    std::condition_variable_any cv;
    size_t index = 0;

    LOG_INFO(logger_, "Started");

    while (!st.stop_requested())
    {
        uint64_t seed{};
        std::mutex mutex;
        bool completed{false};
        const SeedRequest request(&seed, &index, &completed, &mutex, &cv);
        std::unique_lock lock(mutex);
        seeds_.Push(request);
        LOG_DEBUG(logger_, "Push request");

        cv.wait(lock, [&completed] {return completed;});
        LOG_DEBUG(logger_, "Complete request {}", seed);
        std::mt19937_64 rng(seed);

        LowerTriangular::Fill(matrix_, rng);
        LOG_TRACE(logger_, "Generate matrix \n{}", matrix_);

        sleep(10);

        matrix_.data.clear();
    }

    LOG_INFO(logger_, "Stopped");
}
