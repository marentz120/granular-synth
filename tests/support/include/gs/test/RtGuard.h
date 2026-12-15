// Test-only allocation/deallocation guard. This instruments global new/delete only.
// It does NOT detect malloc-family calls, locks, I/O, syscalls, system-library allocations,
// cross-thread events or unbounded work. It is not a real-time-safety proof.
#ifndef GS_TEST_RTGUARD_H
#define GS_TEST_RTGUARD_H

#include <cstddef>

namespace gs::test {

class RealtimeSectionGuard {
public:
    RealtimeSectionGuard() noexcept;
    ~RealtimeSectionGuard() noexcept;

    RealtimeSectionGuard(const RealtimeSectionGuard&) = delete;
    RealtimeSectionGuard& operator=(const RealtimeSectionGuard&) = delete;
    RealtimeSectionGuard(RealtimeSectionGuard&&) = delete;
    RealtimeSectionGuard& operator=(RealtimeSectionGuard&&) = delete;
};

bool realtimeSectionActive() noexcept;
std::size_t realtimeViolationCount() noexcept;
void resetRealtimeViolations() noexcept;
void recordRealtimeViolation() noexcept;

} // namespace gs::test

#endif
