#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <memory>


class Cell
{
    public:
    Cell(): ctr(0),logit(0)
    {
        
    }
    Cell(int ctr,int logit): ctr(ctr), logit(logit)
    {

    }
    private:
    int ctr;
    int logit;

};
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
    auto  s=[&](int i)->int{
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
    std::lock_guard<std::mutex> lock(std::mutex);
    auto a = std::make_shared<Cell>(); // Count = 1
    std::weak_ptr<Cell> b = a;  // Count = 1


}