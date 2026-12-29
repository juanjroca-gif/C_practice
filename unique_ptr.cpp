
#include <iostream>
#include <iomanip>
#include <memory>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>

constexpr std::size_t N = 1000000;

struct Data
{
    int value = 42;
};

template<typename T>
inline void escape(const T& value)
{
    asm volatile(
        ""
        :
        : "g"(&value)
        : "memory"
    );
}

double benchmark(
    int num_threads,
    bool shared_control_block)
{
    auto common = std::make_shared<Data>();

    std::atomic<int> ready{0};
    std::atomic<bool> start{false};

    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    for (int i = 0; i < num_threads; ++i)
    {
        threads.emplace_back([&]()
        {
            // Allocate before the timed region.
            auto owner = shared_control_block
                ? common
                : std::make_shared<Data>();

            ready.fetch_add(
                1, std::memory_order_release);

            while (!start.load(
                std::memory_order_acquire))
            {
                std::this_thread::yield();
            }

            for (std::size_t j = 0; j < N; ++j)
            {
                auto copy = owner;
                escape(copy);
            }
        });
    }

    while (ready.load(
        std::memory_order_acquire) != num_threads)
    {
        std::this_thread::yield();
    }

    const auto begin =
        std::chrono::steady_clock::now();

    start.store(
        true, std::memory_order_release);

    for (auto& thread : threads)
        thread.join();

    const auto end =
        std::chrono::steady_clock::now();

    const double elapsed_ns =
        std::chrono::duration<double, std::nano>(
            end - begin).count();

    return elapsed_ns / (N * num_threads);
}

int main()
{
    std::cout << "Hardware threads: "
              << std::thread::hardware_concurrency()
              << "\n\n";

    std::cout << std::setw(10) << "Threads"
              << std::setw(20) << "Independent"
              << std::setw(20) << "Shared"
              << std::setw(15) << "Ratio"
              << '\n';

    for (int n : {1, 2, 4, 8})
    {
        double independent = benchmark(n, false);
        double shared = benchmark(n, true);

        std::cout
            << std::fixed
            << std::setprecision(3)
            << std::setw(10) << n
            << std::setw(20) << independent
            << std::setw(20) << shared
            << std::setw(14)
            << shared / independent
            << "x\n";
    }
}
