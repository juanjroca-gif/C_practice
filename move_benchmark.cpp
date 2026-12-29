
#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>
#include <utility>

using Clock = std::chrono::steady_clock;

constexpr size_t ELEMENTS = 1000000;
constexpr int ITERATIONS = 1;

volatile float checksum = 0.0f;

void PrintStatistics(
    const char* name,
    std::vector<double>& times)
{
    std::sort(times.begin(), times.end());

    double sum = 0.0;

    for (double time : times)
        sum += time;

    std::cout << "\n" << name << "\n"
              << "Mean: " << sum / times.size()
              << " us\n"
              << "P50: " << times[times.size() / 2]
              << " us\n"
              << "P99: " << times[
                     static_cast<size_t>(
                         0.99 * (times.size() - 1))]
              << " us\n"
              << "Max: " << times.back()
              << " us\n";
}

int main()
{
    std::vector<double> copyTimes;
    std::vector<double> moveTimes;

    copyTimes.reserve(ITERATIONS);
    moveTimes.reserve(ITERATIONS);

    for (int i = 0; i < ITERATIONS; ++i)
    {
        // Prepare source outside measured interval.
        std::vector<float> source(ELEMENTS, 1.0f);
        printf("source data address: %p, source vector address: %p\n", &source, source.data());

        auto start = Clock::now();

        std::vector<float> destination = source;

        auto end = Clock::now();
        printf("destination data address: %p, destination vector address: %p\n", &destination, destination.data());
        checksum = destination[i % ELEMENTS];

        copyTimes.push_back(
            std::chrono::duration<double, std::micro>(
                end - start).count());
    }

    for (int i = 0; i < ITERATIONS; ++i)
    {
        // Prepare source outside measured interval.
        printf("MOVE\n");
        const std::vector<float> source(ELEMENTS, 1.0f);
        printf("source data address: %p, source vector address: %p\n", &source, source.data());
        auto start = Clock::now();

        std::vector<float> destination =
            std::move(source);

        auto end = Clock::now();

        checksum = destination[i % ELEMENTS];
        printf("destination data address: %p, destination vector address: %p\n", &destination, destination.data());

        moveTimes.push_back(
            std::chrono::duration<double, std::micro>(
                end - start).count());
    }

    PrintStatistics("Copy construction", copyTimes);
    PrintStatistics("Move construction", moveTimes);

    std::cout << "\nChecksum: " << checksum << '\n';
}
