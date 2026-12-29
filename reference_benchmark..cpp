
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>

struct Detection
{
    float x;
    float y;
    float velocity;
    float probability;
};

constexpr std::size_t ITERATIONS = 10000000;

volatile float sink = 0.0f;

__attribute__((noinline, noclone))
float byValue(Detection detection)
{
    return detection.x + detection.y
         + detection.velocity
         + detection.probability;
}

__attribute__((noinline, noclone))
float byReference(const Detection& detection)
{
    return detection.x + detection.y
         + detection.velocity
         + detection.probability;
}

__attribute__((noinline, noclone))
float byPointer(const Detection* detection)
{
    return detection->x + detection->y
         + detection->velocity
         + detection->probability;
}

template <typename Function>
void benchmark(const char* name, Function function)
{
    float result = 0.0f;

    for (std::size_t i = 0; i < 10000; ++i)
    {
        result += function(i);
    }

    result = 0.0f;

    const auto start =
        std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < ITERATIONS; ++i)
    {
        result += function(i);
    }

    const auto end =
        std::chrono::steady_clock::now();

    sink = result;

    const double ns =
        std::chrono::duration<double, std::nano>(
            end - start).count();

    std::cout << std::left
              << std::setw(22) << name
              << std::fixed
              << std::setprecision(3)
              << ns / ITERATIONS
              << " ns/iteration\n";
}

int main()
{
    Detection detection{1.0f, 2.0f, 3.0f, 0.9f};

    benchmark("By value", [&](std::size_t i)
    {
        detection.x = static_cast<float>(i % 100);

        return byValue(detection);
    });

    benchmark("By reference", [&](std::size_t i)
    {
        detection.x = static_cast<float>(i % 100);

        return byReference(detection);
    });

    benchmark("By pointer", [&](std::size_t i)
    {
        detection.x = static_cast<float>(i % 100);

        return byPointer(&detection);
    });
}
