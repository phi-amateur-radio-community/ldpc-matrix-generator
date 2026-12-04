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
#include <self/tester/TestData.hpp>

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

        LdpcEncoder encoder(matrix_);
        LOG_TRACE(logger_, "Initialize the encoder");

        std::vector<uint64_t> code;
        encoder.Load(code);

        { //TEST
            TannerMatrix matrix = ToTannerMatrix(matrix_);
        }

        size_t data_index = 0;
        size_t noise_index = 0;
        std::array<std::vector<double>, 64> signal;

        for (std::vector<double>& data : signal)
            data.resize(matrix_.width);

        while (data_index < TestData::data.size())
        {
            code.resize(matrix_.width - matrix_.height);
            code.reserve(matrix_.width);

            for (size_t i = 0; i < matrix_.width - matrix_.height; i++)
            {
                code[i] = TestData::data[data_index];
                data_index++;
            }

            encoder.Encode();

            for (size_t i = 0; i < matrix_.width; i++)
            {
                for (size_t j = 0; j < 64; j++)
                    signal[j][i] =
                        (code[i] & (static_cast<uint64_t>(1) << j) ? -1.0 : 1.0)
                        + TestData::noise[noise_index];
                noise_index++;
            }

            // TODO

            code.clear();
        }

        sleep(10);

        matrix_.data.clear();
    }

    LOG_INFO(logger_, "Stopped");
}
