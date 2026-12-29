#include <iostream>
#include <cstddef>
#include <utility>
#include <cassert>

struct SensorPoint
{
    float x;
    float y;
    float confidence;
};

class SensorBuffer
{
private:
    SensorPoint* data_;
    std::size_t size_;

public:

    explicit SensorBuffer(std::size_t size)
        : data_(new SensorPoint[size]),
          size_(size)
    {
    }

    // 1. Destructor
    ~SensorBuffer()
    {
        delete[] data_;
        size_=0;
    }

    SensorBuffer(const SensorBuffer&) = delete;
    SensorBuffer& operator=(const SensorBuffer&) = delete;
    


    // 4. Move constructor
    SensorBuffer(SensorBuffer&& other) noexcept
            :data_(other.data_), size_(other.size_)
    {
          other.data_=nullptr;
          other.size_=0;
    }

    // 5. Move assignment operator
    SensorBuffer& operator=(SensorBuffer&& other) noexcept
    {
        if(this!= &other)
        {
            delete[] data_;
            data_=other.data_;            
            this->size_=size_;
            other.data_=nullptr;
            other.size_=0;
        }
        return *this;
    }

    SensorPoint* data() noexcept
    {
        return data_;
    }

    std::size_t size() const noexcept
    {
        return size_;
    }
};
