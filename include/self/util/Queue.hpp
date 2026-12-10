// =======================================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /include/self/util/Queue.hpp
// Header for queue.


#pragma once

#include <mutex>
#include <queue>
#include <condition_variable>

template<typename T>
class BlockingQueue
{
public:
    void Push(T element);
    bool Pop(T& element);

    void Close();

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<T> queue_;
    bool closed_ = false;
};

template <typename T>
void BlockingQueue<T>::Push(T element)
{
    {
        std::lock_guard lock(mutex_);
        queue_.push(std::move(element));
    }
    cv_.notify_all();
}

template <typename T>
bool BlockingQueue<T>::Pop(T& element)
{
    std::unique_lock lock(mutex_);
    cv_.wait(lock, [this]
    {
        return closed_ || !queue_.empty();
    });

    if (queue_.empty() && closed_) return false;

    element = std::move(queue_.front());
    queue_.pop();

    return true;
}

template <typename T>
void BlockingQueue<T>::Close()
{
    closed_ = true;
    cv_.notify_all();
}
