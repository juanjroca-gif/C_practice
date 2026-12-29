#include <iostream>
#include <numeric>
#include <vector>
#include <cstddef>
#include <stdexcept>

class MovingAverage
{
private:

    
    std::vector<double > buffer;
    int curr_idx =0;
    int window_size_;
    int count_;
    double running_sum_;

public:

    explicit MovingAverage(std::size_t window_size):window_size_(window_size)
    {
        buffer.resize(window_size,0);
        curr_idx=0;
        running_sum_=0;
        count_=0;
    }

    double update(double measurement)
    {
        
    if(window_size_==0 || count_==0)
    {
        return 0.0;
    }   
    if (count_ == window_size_)
    {
        // TODO 1: Subtract oldest measurement
        running_sum_-=buffer[0];
        curr_idx=0;
    

    }
    else
    {
        ++count_;
    }

    // TODO 2: Overwrite oldest measurement
    buffer[curr_idx]=measurement;

    running_sum_+=measurement;

    ++curr_idx;
    return running_sum_/count_;

    }

    void reset()
    {
        // TODO
    }
};

int main()
{
    MovingAverage filter(5);

    for (double value : {10, 12, 14, 16,
                         18, 20, 22, 24})
    {
        std::cout << filter.update(value)
                  << '\n';
    }

    return 0;
}