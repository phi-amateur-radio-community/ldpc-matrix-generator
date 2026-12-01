// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/util/Queue.hpp
// Header for queue.


#pragma once

#include <mutex>
#include <queue>

template<typename T>
class BlockingQueue
{
public:
    void push(T element);
    void pop(T& element);

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<T> queue_;
};
