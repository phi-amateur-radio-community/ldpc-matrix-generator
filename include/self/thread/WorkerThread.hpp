// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/thread/WorkerThread.hpp
// Header for worker thread.


#pragma once

#include <self/util/Queue.hpp>
#include <self/generate/random/SeedRequest.hpp>
#include <self/log/Logger.hpp>
#include <self/tester/RecordRequest.hpp>

class WorkerThread
{
public:
    WorkerThread(
        const size_t& number,
        BlockingQueue<SeedRequest>& seeds,
        BlockingQueue<RecordRequest>& recorder
    );

    void Run(const std::stop_token& st);

private:
    ThreadLogger logger_;

    BlockingQueue<SeedRequest>& seeds_;
    BlockingQueue<RecordRequest>& recorder_;
};
