#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>



class Buffer
{
public:
    float* data;
    size_t size;

    Buffer(size_t n)
        : data(new float[n]), size(n)
    {
    }

    ~Buffer()
    {
        delete[] data;
    }

    Buffer& operator=(Buffer&)=default;
};

int main()
{
    std::vector<int> data;
    int a=10;
    int* aptr=&a;
    int& b=a;

    data.reserve(3);
    data.push_back(10);
    data.push_back(20);
    data.push_back(30);
    int* ptr =&data[0];
    data.resize(40);
    
    std::cout << ptr[0] << '\n';
    
    

}      