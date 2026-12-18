#include "granular/core/spsc_transfer_queue.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <thread>
#include <utility>

namespace
{

using granular::core::SpscTransferQueue;

constexpr std::uint64_t kItemCount = 50000U;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int test_capacity_and_ownership()
{
    SpscTransferQueue<std::unique_ptr<int>, 2U> queue;

    auto first = std::make_unique<int>(11);
    auto second = std::make_unique<int>(22);
    auto rejected = std::make_unique<int>(33);

    if (!queue.try_push(std::move(first)) || first)
    {
        return fail("first push did not transfer ownership");
    }
    if (!queue.try_push(std::move(second)) || second)
    {
        return fail("second push did not transfer ownership");
    }
    if (queue.try_push(std::move(rejected)) || !rejected || *rejected != 33)
    {
        return fail("full queue did not preserve producer ownership");
    }

    auto popped_first = queue.try_pop();
    auto popped_second = queue.try_pop();
    if (!popped_first || !*popped_first || **popped_first != 11
        || !popped_second || !*popped_second || **popped_second != 22)
    {
        return fail("queue did not preserve FIFO ownership transfer");
    }
    if (queue.try_pop())
    {
        return fail("empty queue returned an item");
    }

    return 0;
}

int test_single_producer_consumer_stress()
{
    SpscTransferQueue<std::unique_ptr<std::uint64_t>, 64U> queue;
    std::atomic<bool> failed{false};

    std::thread producer([&queue, &failed]() {
        for (std::uint64_t value = 0U; value < kItemCount; ++value)
        {
            auto item = std::make_unique<std::uint64_t>(value);
            while (!queue.try_push(std::move(item)))
            {
                if (failed.load(std::memory_order_relaxed))
                {
                    return;
                }
                std::this_thread::yield();
            }
        }
    });

    std::uint64_t expected = 0U;
    while (expected < kItemCount)
    {
        auto item = queue.try_pop();
        if (!item)
        {
            std::this_thread::yield();
            continue;
        }

        if (!*item || **item != expected)
        {
            failed.store(true, std::memory_order_relaxed);
            break;
        }
        ++expected;
    }

    producer.join();
    if (failed.load(std::memory_order_relaxed) || expected != kItemCount)
    {
        return fail("SPSC concurrent transfer stress failed");
    }
    if (queue.try_pop())
    {
        return fail("SPSC queue retained an unexpected item after stress");
    }

    return 0;
}

} // namespace

int main()
{
    if (test_capacity_and_ownership() != 0)
    {
        return 1;
    }
    if (test_single_producer_consumer_stress() != 0)
    {
        return 1;
    }

    std::cout << "SPSC transfer queue tests passed\n";
    return 0;
}
