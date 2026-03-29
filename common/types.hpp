#ifndef POSEIDON_COMMON_TYPES_HPP
#define POSEIDON_COMMON_TYPES_HPP

#include <cstdint>

namespace poseidon::common::types
{
struct ActuatorCommands
{
    double port_cmd{};
    double stb_cmd{};
};
struct Message 
{
    int64_t timestamp{};
    ActuatorCommands commands{};
};
struct LoadVector
{
    double surge_force{};
    double yaw_moment{};
};
struct JoystickReadings
{
    double left_stick_y_normalized{};
    double right_stick_x_normalized{};
};
} // namespace poseidon::common::types


#endif
