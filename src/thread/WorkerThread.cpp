// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/thread/WorkerThread.cpp
// Thread for worker.


#include <iostream>
#include <self/thread/WorkerThread.hpp>

#include <random>
#include <unistd.h>

#include <self/generate/method/LowerTriangular.hpp>
#include <self/tester/Encoder.hpp>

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

        {// Test
            LdpcEncoder encoder(matrix_);

            std::vector<uint64_t> code;
            code.reserve(matrix_.width);

            for (size_t i = 0; i < matrix_.width - matrix_.height; i++)
                code.push_back(TestData::data[i]);

            encoder.Load(code);
            for (uint64_t data : code)
                std::cout << std::format("{:064b}", data) << std::endl;
            for (size_t j = 0; j < matrix_.width - matrix_.height; j++)
                std::cout << std::format("{:064b}", 0) << std::endl;
            LOG_INFO(logger_, "");

            for (size_t i = 0; i < matrix_.height; i++)
            {
                encoder.EncodeStep();
                for (uint64_t data : code)
                    std::cout << std::format("{:064b}", data) << std::endl;
                for (size_t j = 0; j < matrix_.width - matrix_.height - i - 1; j++)
                    std::cout << std::format("{:064b}", 0) << std::endl;
                LOG_INFO(logger_, "");
            }
        }

        sleep(10);

        matrix_.data.clear();
    }

    LOG_INFO(logger_, "Stopped");
}
