#pragma once
#include "pros/distance.hpp"
#include "lemlib/pose.hpp"
#include <optional>
#include <vector>

namespace lemlib {

// One distance sensor reading for MCL
struct MclReading {
    double s_x, s_y;      // Position of the sensor's face on the robot (inches, +x = right, +y = forward)
    double angle_deg;     // Direction the sensor faces on the robot (0 = front, 90 = right, 180 = back, 270 = left)
    double reading_in;    // Distance the sensor measured (inches)
};

enum class MCLDistancePosition : int {
    FRONT = 0,
    RIGHT = 90,
    BACK = 180,
    LEFT = 270
};


class PositionedDistance : public pros::Distance {
    public:
        PositionedDistance(pros::v5::Device &device, lemlib::Pose position) : pros::Distance(device) {
            this->position = position;
        }

        PositionedDistance(const std::uint8_t port, lemlib::Pose position) : pros::Distance(port) {
            this->position = position;
        }

        PositionedDistance(const pros::v5::Distance& sensor, lemlib::Pose position) : pros::Distance(sensor) {
            this->position = position;
        }

        std::optional<MclReading> getReading(bool validate = true);

        static std::vector<MclReading> assembleReadings(std::vector<std::optional<MclReading>> readings);
    
    protected:
    lemlib::Pose position = Pose(0,0,0);

};
} // namespace lemlib
