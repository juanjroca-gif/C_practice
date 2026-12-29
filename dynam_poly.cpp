#include <memory>
#include <utility>
#include <iostream>
#include <iomanip>
#include <memory>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>

class Sensor
{
public:
    virtual float process(float x) const = 0;

    virtual ~Sensor() = default;
};

class Radar : public Sensor
{
public:
    float process(float x) const override
    {
        return x * 0.8f;
    }
};

class Lidar : public Sensor
{
public:
    float process(float x) const override
    {
        return x * 0.5f;
    }
};

float run(const Sensor& sensor, float x)
{
    return sensor.process(x);
}


template<typename SensorType>
float runs(const SensorType& sensor, float x)
{
    return sensor.process(x);
}

int  main() {

    Radar radar;
    Lidar lidar;
    std::cout<< run(radar, 3)<<"\n";
     std::cout<< run(lidar, 3)<<"\n";
     std::cout<< runs(radar, 3)<<"\n";
      std::cout<< runs(lidar, 3)<<"\n";
}