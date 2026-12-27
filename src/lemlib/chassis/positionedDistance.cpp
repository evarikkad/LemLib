#include "lemlib/chassis/positionedDistance.hpp"
#include <optional>

std::optional<lemlib::MclReading> lemlib::PositionedDistance::getReading(bool validate){
    if(!this->is_installed()){
        return std::nullopt;
    }

    if(this->get() == 9999 || this->get() == INT32_MAX){
        return std::nullopt;
    }

    return lemlib::MclReading{
        .s_x = position.x,
        .s_y = position.y,
        .angle_deg = position.theta,
        .reading_in = this->get() / 25.4
    };
}

std::vector<lemlib::MclReading> lemlib::PositionedDistance::assembleReadings(std::vector<std::optional<MclReading>> readings){
    std::vector<lemlib::MclReading> valid_readings;
    for(auto& reading : readings){
        if(reading.has_value()){
            valid_readings.push_back(reading.value());
        }
    }
    return valid_readings;
}