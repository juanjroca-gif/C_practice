
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <vector>

struct Cell
{
    float logit = 0.0f;
    float probability = 0.5f;

    std::uint32_t missing_counter = 0;
    std::uint32_t sensor_mask = 0;
};

struct GridBuffer
{
    explicit GridBuffer(std::size_t n)
        : cells(n)
    {
    }

    std::vector<Cell> cells;

    std::uint64_t frame_id = 0;
};

class GridPool
{
public:
    struct Deleter
    {
        GridPool* pool = nullptr;

        void operator()(
            GridBuffer* buffer) const noexcept
        {
            if (buffer)
            {
                pool->release(buffer);
            }
        }
    };

    using Handle =
        std::unique_ptr<GridBuffer, Deleter>;

    GridPool(
        std::size_t capacity,
        std::size_t cellsPerGrid)
    {
        storage_.reserve(capacity);
        free_.reserve(capacity);

        for (std::size_t i = 0;
             i < capacity; ++i)
        {
            storage_.push_back(
                std::make_unique<GridBuffer>(
                    cellsPerGrid));

            free_.push_back(
                storage_.back().get());
        }
    }

    GridPool(const GridPool&) = delete;
    GridPool& operator=(const GridPool&) = delete;

    Handle acquire()
    {
        std::lock_guard<std::mutex> lock(mutex_);

        if (free_.empty())
        {
            return Handle(
                nullptr, Deleter{this});
        }

        GridBuffer* buffer = free_.back();

        free_.pop_back();

        return Handle(
            buffer, Deleter{this});
    }

    std::size_t available() const
    {
        std::lock_guard<std::mutex> lock(mutex_);

        return free_.size();
    }

private:
    void release(GridBuffer* buffer) noexcept
    {
        std::lock_guard<std::mutex> lock(mutex_);

        free_.push_back(buffer);
    }

    std::vector<std::unique_ptr<GridBuffer>>
        storage_;

    std::vector<GridBuffer*> free_;

    mutable std::mutex mutex_;
};

int main()
{
    constexpr std::size_t CELLS = 80000;

    GridPool pool(4, CELLS);
    auto a: [&](int a)
    {};

    std::cout << "Available: "
              << pool.available() << '\n';

    {
        auto frame = pool.acquire();

        if (!frame)
        {
            return 1;
        }

        frame->frame_id = 100;

        frame->cells[0].logit = 2.5f;

        std::cout << "Available: "
                  << pool.available() << '\n';

        auto consumer = std::move(frame);

        std::cout << "Frame: "
                  << consumer->frame_id << '\n';

        std::cout << "Logit: "
                  << consumer->cells[0].logit
                  << '\n';

    } // Automatically returned to the pool.

    std::cout << "Available: "
              << pool.available() << '\n';
}
