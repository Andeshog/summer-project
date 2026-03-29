#ifndef POSEIDON_JOYSTICK_INTERFACE_HPP
#define POSEIDON_JOYSTICK_INTERFACE_HPP

#include <cstdint>
#include <string_view>

namespace poseidon::joystick_interface
{
static constexpr uint16_t port = 12345;
static constexpr std::string_view ip = "192.168.39.158";

namespace types
{
struct ActuatorCommands
{
    double port_cmd{};
    double std_cmd{};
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
} // namespacce types

constexpr types::ActuatorCommands calculate_thrust(const types::LoadVector& tau)
{
    auto port_cmd = 0.5 * tau.surge_force + tau.yaw_moment; 
    auto stb_cmd = 0.5 * tau.surge_force - tau.yaw_moment;
    return {.port_cmd = port_cmd, .std_cmd = stb_cmd};
}
} // namespace poseidon::joystick_interface

#endif /* POSEIDON_JOYSTICK_INTERFACE_HPP */

