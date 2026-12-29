
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

struct Cell
{
    float logit;
    float probability;
    uint32_t missing_counter;
    uint32_t sensor_mask;
};

constexpr std::size_t N = 80000;
constexpr std::size_t FRAMES = 1000;

volatile float sink = 0.0f;

template <typename Function>
void benchmark(const char* name, Function function)
{
    float result = 0.0f;

    for (int i = 0; i < 20; ++i)
    {
        sink = function();
    }

    const auto start =
        std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < FRAMES; ++i)
    {
        result += function();

        // Prevent hoisting repeated memory reads.
        asm volatile("" : : : "memory");
    }

    const auto end =
        std::chrono::steady_clock::now();

    sink = result;

    const double us =
        std::chrono::duration<double, std::micro>(
            end - start).count();

    std::cout << std::left
              << std::setw(25) << name
              << std::fixed
              << std::setprecision(3)
              << us / FRAMES
              << " us/frame\n";
}

int main()
{
    std::vector<Cell> cells(N);

    std::vector<Cell*> sequential;
    sequential.reserve(N);

    for (std::size_t i = 0; i < N; ++i)
    {
        cells[i].logit =
            static_cast<float>(i % 100) * 0.01f;

        sequential.push_back(&cells[i]);
    }

    std::vector<Cell*> randomized = sequential;

    std::mt19937 rng(42);

    std::shuffle(
        randomized.begin(),
        randomized.end(),
        rng);

    benchmark("Contiguous traversal", [&]()
    {
        float sum = 0.0f;

        for (const Cell& cell : cells)
        {
            sum += cell.logit;
        }

        return sum;
    });

    benchmark("Sequential pointers", [&]()
    {
        float sum = 0.0f;

        for (const Cell* cell : sequential)
        {
            sum += cell->logit;
        }

        return sum;
    });

    benchmark("Randomized pointers", [&]()
    {
        float sum = 0.0f;

        for (const Cell* cell : randomized)
        {
            sum += cell->logit;
        }

        return sum;
    });
}
