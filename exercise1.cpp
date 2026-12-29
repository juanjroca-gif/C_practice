#include <stdexcept>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <cmath>

class UltrasonicMeasurement {
  static constexpr float MIN_CONFIDENCE = 0.0;
  static constexpr float MAX_CONFIDENCE = 1.0;
  static constexpr double MIN_DISTANCE = 0.0;
  static constexpr double MAX_DISTANCE = 8.0;
  static constexpr uint16_t MAX_ID = 11;

private:
  double distance_{0.0};
  float confidence_{0.0f};
  uint16_t sensor_id_{0};
  static constexpr bool isValidDistance(double distance) noexcept {
    return (distance < MAX_DISTANCE && distance > MIN_DISTANCE &&
            !std::isnan(distance));
  }
  static constexpr bool isValidConfidence(float confidence) noexcept {
    return (confidence < MAX_CONFIDENCE && confidence > MIN_CONFIDENCE &&
            !std::isnan(confidence));
  }
  static constexpr bool isValidId(int sensor_id) noexcept {
    return sensor_id >= 0 && sensor_id <= MAX_ID;
  }
  

public:
  explicit UltrasonicMeasurement(uint16_t sensor_id = 0, double distance = 0.0,
                                 float confidence = 0.0f)
      : distance_(distance), confidence_(confidence), sensor_id_(sensor_id)
  // Validation
  {
    if (!isValidDistance(distance)) {
      throw ::std::invalid_argument("invalid distance");
    }
    if (!isValidConfidence(confidence)) {
      throw ::std::invalid_argument("invalid confidence");
    }
    if (!isValidId(sensor_id)) {
      throw ::std::invalid_argument("invalid sensorId");
    }
  }

  [[nodiscard]] uint16_t getSensorId() const noexcept { return sensor_id_; }
  [[nodiscard]] double getDistance() const noexcept { return distance_; }
  [[nodiscard]] float getConfidence() const noexcept { return confidence_; }

  [[nodiscard]] bool updateDistance(const double d) noexcept {
    if (!isValidDistance(d)) {
      return false;
    }
    distance_ = d;
    return true;
  }
  [[nodiscard]] bool updateConfidence(const float c) noexcept {
    if (!isValidConfidence(c)) {
      return false;
    }
    confidence_ = c;
    return true;
  }
  void reset() noexcept {
    confidence_ = 0.0f;
    distance_ = 0.0;
  }
};

class SensorFrame {
private:
  static constexpr std::size_t MAX_SENSORS = 12;

  std::vector<UltrasonicMeasurement> measurements_;
  

  UltrasonicMeasurement *find_function(std::uint16_t sensor_id) {
    auto measurement = std::find_if(measurements_.begin(), measurements_.end(),
                           [sensor_id](const UltrasonicMeasurement a) {
                             return a.getSensorId() == sensor_id;
                           });
    if (measurement == measurements_.end())
      return nullptr;

    return &(*measurement);
  }

public:
  SensorFrame() { measurements_.reserve(MAX_SENSORS); }

  [[nodiscard]]
  bool addMeasurement(const UltrasonicMeasurement &measurement) {
    if (measurements_.size() >= MAX_SENSORS) {
      return false;
    }
    if (findById(measurement.getSensorId())){    return false;}
    measurements_.push_back(measurement);
    return true;
  }

  [[nodiscard]]
  std::size_t size() const noexcept {
    return measurements_.size();
  }

  [[nodiscard]]
  const UltrasonicMeasurement &getMeasurement(std::size_t index) const {
    return measurements_.at(index);
  }

  [[nodiscard]]
  const std::vector<UltrasonicMeasurement> &getMeasurements() const noexcept {
    return measurements_;
  }

  [[nodiscard]]
  const UltrasonicMeasurement*  findById(std::uint16_t sensor_id) const noexcept {
      auto it = std::find_if(measurements_.begin(), measurements_.end(),
                              [sensor_id](const UltrasonicMeasurement &m) {
                                return m.getSensorId() == sensor_id;
                              });

  if (it == measurements_.end()){    return nullptr;}

  return &(*it);
}

[[nodiscard]]
bool updateDistance(std::uint16_t sensor_id, double distance) {
  auto it = find_function(sensor_id);
  if (it == nullptr) {    return false;  }
  return it->updateDistance(distance);
}

void reset() noexcept { measurements_.resize(MAX_SENSORS); }
}
;

int main() {
  // Test 1: Default initialization
  UltrasonicMeasurement m1;
}