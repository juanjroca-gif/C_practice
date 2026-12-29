#include <forward_list>
#include <vector>
#include <algorithm>
#include <cstddef>

struct Measurement
{
    int x;
    int y;
    float confidence;
    int sensor_id;
};
 std::vector<Measurement> output_;
constexpr int GRID_WIDTH = 400;
constexpr int GRID_HEIGHT = 200;
constexpr int TOTAL_CELLS = GRID_WIDTH * GRID_HEIGHT;

std::vector<Measurement> deduplicate(
    const std::vector<Measurement>& input)
{
    output_.clear();

    std::vector<int> lookup(TOTAL_CELLS, -1);
    
    for (const auto& m : input)
{
    if (m.x < 0 || m.x >= GRID_WIDTH ||
        m.y < 0 || m.y >= GRID_HEIGHT)
    {
        continue;
    }

    // Process valid measurements
    int linear_coord = m.y * GRID_WIDTH +m.x;
      int output_index = lookup[linear_coord];
      if (output_index == -1)
    {
        output_index = output_.size();
        output_.push_back(m);

        // TODO: Insert measurement into output
    }
    else
    {
        if(m.confidence > output_[output_index].confidence )
        {
            output_[output_index].confidence = m.confidence;
        }

        // TODO: Replace measurement if better
    }
    
}

    return output;
}