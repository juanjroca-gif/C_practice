#include <iostream>
#include <algorithm>
#include <vector>
#include <cstddef>
#include <stdexcept>
#include <cassert>
#include <cmath>

struct RadarPoint
{
    float x;
    float y;
    float velocity;
    float rcs;

    RadarPoint(float x_,
               float y_,
               float velocity_,
               float rcs_)
        : x(x_),
          y(y_),
          velocity(velocity_),
          rcs(rcs_)
    {
    }
};

class RadarBuffer
{
    static constexpr std::size_t MAX_DETECTIONS = 10000;
private:

    std::vector<RadarPoint> detections_;
    size_t max_points_{0};

public:

    explicit RadarBuffer(std::size_t max_points):
    max_points_(max_points)
    {
        if (max_points == 0 ||   max_points > MAX_DETECTIONS){ throw std::invalid_argument( "Unsupported radar buffer capacity");}
        detections_.reserve(max_points_);
    }

    [[nodiscard]]
    bool addPoint(const RadarPoint& point)
    {
        if(detections_.size() >= max_points_ ){return false;}
        detections_.push_back(point);
        return true;
    }

    [[nodiscard]]
    bool emplacePoint(
        float x,
        float y,
        float velocity,
        float rcs)
    {
        if(detections_.size() >= max_points_ ){return false;}
        detections_.emplace_back(x,y,velocity,rcs) ;
        return true;
    }

    [[nodiscard]]
    const RadarPoint& at(std::size_t index) const
    {
        return detections_.at(index);
    }

    [[nodiscard]]
    const std::vector<RadarPoint>&
    getPoints() const noexcept
    {
        return detections_;
    }

    [[nodiscard]]
    std::size_t size() const noexcept
    {
        return detections_.size();
    }

    [[nodiscard]]
    std::size_t capacity() const noexcept
    {
        return detections_.capacity();
    }

    [[nodiscard]]
    std::size_t memoryBytes() const noexcept
    {
        return detections_.size()*sizeof(RadarPoint);
    }

    void reset() noexcept
    {
        detections_.clear();
    }
};