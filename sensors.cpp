#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>

class Sensor
{
public:

     virtual void process()
    {
        std::cout << "Generic sensor\n";
    }

    ~Sensor() = default;
    
};

class Radar : public Sensor
{
public:

    void process() override
    {
        std::cout << "Radar processing\n";
    }

   
};


class Camera : public Sensor
{
public:

    void process() override
    {
        std::cout << "Camera processing\n";
    }

   
};

int main()
{
std::vector<std::shared_ptr<Sensor>> sensors;
Sensor* processor;




sensors.push_back(std::make_unique<Radar>());

sensors.push_back(std::make_unique<Camera>());
sensors[0]->process();
sensors[1]->process();

for (auto s : sensors)
s->process();

    return 0;
}