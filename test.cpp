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

template <typename Function>
void bench(const char*name, Function function)
{
    int i=2;

    printf("Function: %s, %d\n", name, function(i));
}
int main()
{
    int arr[2]={2,3};
    auto  [&]s(int i){
        return i +arr[0];
    };

    bench("add", [&](int i)
    {
        return arr[0] + arr[1] + i;
        
    });

    bench("mult", [&](int i)
    {
        return arr[0] * arr[1] * i;
        
    });

}