#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>

struct SensorPoint
{
    float x;
    float y;
    float confidence;
};

class SensorFrame
{
private:
    std::vector<SensorPoint>* points_;

public:

    SensorFrame()
    {
        points_ = new std::vector<SensorPoint>();
        points_->emplace_back(Args &&args...)
    }

    ~SensorFrame()
    {
        delete points_;
    }

    void addPoint(SensorPoint point)
    {
        points_->push_back(point);
    }

    std::vector<SensorPoint> getPoints()
    {
        return *points_;
    }

   void filterPoints(float threshold)
{
    
    points_->erase(
        std::remove_if(
            points_->begin(),
            points_->end(),
            [threshold](const SensorPoint& point)
            {
                return point.confidence < threshold;
            }),
        points_->end());
}

    void printPoints()
    {
        for (auto point : *points_)
        {
            std::cout << point.x << " "
                      << point.y << " "
                      << point.confidence
                      << std::endl;
        }
    }
};

void processFrame(SensorFrame frame)
{
    auto points = frame.getPoints();

    std::cout << "Processing "
              << points.size()
              << " points"
              << std::endl;
}

int main()
{
    SensorFrame frame;
    std::vector<SensorPoint> points;

    std::unique_ptr<SensorPoint> a;
    SensorPoint* b=a.get();
    b.

    points.reserve(100000);

    points[0] = {1.0f, 2.0f, 0.9f};
    points.at(0)= {1.0f, 2.0f, 0.9f};

    frame.addPoint({1.0f, 2.0f, 0.9f});
    frame.addPoint({2.0f, 3.0f, 0.2f});
    frame.addPoint({3.0f, 4.0f, 0.8f});
    frame.addPoint({4.0f, 5.0f, 0.1f});

    frame.filterPoints(0.5f);

    processFrame(frame);

    frame.printPoints();

    return 0;
}