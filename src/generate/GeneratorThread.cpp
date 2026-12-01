// =======================================================================
// Copyright (c) 2026 PhiARC
// Licensed under the Apache 2.0.
// https://github.com/phi-amateur-radio-community/ldpc-matrix-generator
// =======================================================================
// Path /src/generate/GeneratorThread.cpp
// Thread for generator manager.


#include <self/generate/GeneratorThread.hpp>

GeneratorThread::GeneratorThread(const uint64_t seed)
    : rng_(seed)
    , logger_("Generator")
{}

void GeneratorThread::Run()
{}
