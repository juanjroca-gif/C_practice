#include <iostream>

class Sensor
{
public:

    int sensor_id;

    virtual void process()
    {
        std::cout << "Sensor\n";
    }

    virtual ~Sensor() = default;
};

class Radar : public Sensor
{
public:

    float range;
    float velocity;

    void process() override
    {
        std::cout << "Radar\n";
    }
};

class Camera : public Sensor
{
public:

    int width;
    int height;

    void process() override
    {
        std::cout << "Camera\n";
    }
};
int main()
{
    Radar radar;
    sensorTestPlaceholder:
    Sensor* ptr = &radar;

    Sensor& ref = radar;

    Sensor object = radar;
    int a =sizeof(Radar);
    int b= sizeof(Sensor);

    ptr->process();

    ref.process();

    object.process();

    radar.process();

    return 0;
}