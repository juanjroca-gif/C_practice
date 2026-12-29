#include <algorithm>
#include <cstddef>
#include <memory>
#include <vector>
#include <iostream>

struct SensorPoint
{
    float x;
    float y;
    float confidence;
};

class Sensor
{
    std::vector<SensorPoint> measurements_;
    double threshold_;

public:
    explicit Sensor(double threshold) : threshold_(threshold) {}
    virtual ~Sensor() = default;

    virtual void process() = 0;

    virtual void addPoint(const SensorPoint& measurement)
    {
        measurements_.push_back(measurement);
    }

    virtual void reset()
    {
        measurements_.clear();
    }

    virtual const std::vector<SensorPoint>& getPoints() const
    {
        return measurements_;
    }

    virtual std::size_t size() const
    {
        return measurements_.size();
    }

    void filterPoints()
    {
        measurements_.erase(
            std::remove_if(measurements_.begin(), measurements_.end(),
                           [this](const SensorPoint& point) {
                               return point.confidence < threshold_;
                           }),
            measurements_.end());
    }
};

class Radar : public Sensor
{
public:
    using Sensor::Sensor;
    void process() override { filterPoints(); 
    std::cout << "Radar processd " << "\n";}
};

class Camera : public Sensor
{
public:
    using Sensor::Sensor;
    void process() override { filterPoints(); 
        std::cout << "Camera processd " << "\n";}
};

class Ultrasonic : public Sensor
{
public:
    using Sensor::Sensor;
    void process() override { filterPoints(); 
    std::cout << "USS processd " << "\n";}
};

template<typename SensorType>
void addSensor(std::vector<std::unique_ptr<Sensor>>& sensors, double threshold)
{
    sensors.push_back(std::make_unique<SensorType>(threshold));
}

void process(std::vector<std::unique_ptr<Sensor>>& sensors)
{
    
    for(auto it=sensors.begin();it<sensors.end();it++)
        {
            auto s=it->get();
            s->process();
        }
    for(const auto& sensor : sensors)
    {
        sensor->process();
    }
}

int main()
{
    std::vector<std::unique_ptr<Sensor>> sensors;
    addSensor<Radar>(sensors, 0.5);
    addSensor<Camera>(sensors, 0.7);
    addSensor<Ultrasonic>(sensors, 0.3);
    process(sensors);
    return 0;
}
