#include <iostream>
#include <vector>
#include <algorithm>


struct SensorPoint
{
    float x;
    float y;
    float confidence;

};

class SensorFrame
{
private:
    static constexpr std::size_t MAX_POINTS = 100000;
    std::vector<SensorPoint> points;
    std::vector<SensorPoint> points_snapshot;
    

public:
    SensorFrame()
    {                
        points.reserve(MAX_POINTS);  
    }
   

    bool addPoint(const SensorPoint& point)
    {
        if(points.size() < MAX_POINTS)
        {
            points.push_back(point);
            return true;
        }
        else
        {
            return false;
        }
        
    }

    const std::vector<SensorPoint>& getPoints() 
    {
        points_snapshot.resize(points.size());
        for (size_t i=0; i < points.size(); i++)
        {
            points_snapshot[i] = points[i];
        }
        return points_snapshot;
    }


    void reset()
    {
        points.clear();
    }
};