#include "gs/test/RtGuard.h"

#include <cstddef>
#include <iostream>

namespace {
void* volatile g_sink = nullptr;
}

int main() {
    if (gs::test::realtimeSectionActive()) {
        std::cerr << "guard must be inactive by default\n";
        return 1;
    }

    {
        const gs::test::RealtimeSectionGuard outer;
        if (!gs::test::realtimeSectionActive()) return 2;
        {
            const gs::test::RealtimeSectionGuard inner;
            if (!gs::test::realtimeSectionActive()) return 3;
        }
        if (!gs::test::realtimeSectionActive()) return 4;
    }
    if (gs::test::realtimeSectionActive()) return 5;

    gs::test::resetRealtimeViolations();
    {
        const gs::test::RealtimeSectionGuard guard;
        double accumulator = 0.0;
        for (int i = 0; i < 64; ++i) {
            accumulator += static_cast<double>(i) * 0.5;
        }
        if (accumulator <= 0.0) return 6;
    }
    if (gs::test::realtimeViolationCount() != 0) {
        std::cerr << "allocation-free guarded scope recorded a violation\n";
        return 7;
    }

    gs::test::resetRealtimeViolations();
    {
        const gs::test::RealtimeSectionGuard guard;
        auto* buffer = new int[16];
        g_sink = buffer;
        delete[] buffer;
    }
    if (gs::test::realtimeViolationCount() < 2) {
        std::cerr << "new[] and delete[] inside guard were not both detected\n";
        return 8;
    }

    gs::test::resetRealtimeViolations();
    auto* buffer = new int[16];
    g_sink = buffer;
    delete[] buffer;
    if (gs::test::realtimeViolationCount() != 0) {
        std::cerr << "allocation outside guard was unexpectedly recorded\n";
        return 9;
    }

    gs::test::resetRealtimeViolations();
    std::cout << "RtGuard instrumentation tests passed (not a real-time safety proof)\n";
    return 0;
}
