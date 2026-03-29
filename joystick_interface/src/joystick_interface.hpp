#ifndef POSEIDON_JOYSTICK_INTERFACE_HPP
#define POSEIDON_JOYSTICK_INTERFACE_HPP

#include <cstdint>
#include <string_view>
#include <types.hpp>

namespace poseidon::joystick_interface
{
using namespace poseidon::common;

static constexpr uint16_t default_port = 12345;
static constexpr std::string_view default_ip = "192.168.0.112";
static constexpr double surge_gain = 29.0;
static constexpr double yaw_gain = 10.0;
static constexpr double deadband = 0.1;

constexpr double apply_deadband(double value)
{
    return (value > -deadband && value < deadband) ? 0.0 : value;
}

constexpr types::ActuatorCommands calculate_thrust(const types::LoadVector& tau)
{
    auto port_cmd = 0.5 * tau.surge_force + tau.yaw_moment; 
    auto stb_cmd = 0.5 * tau.surge_force - tau.yaw_moment;
    return {.port_cmd = -port_cmd, .stb_cmd = stb_cmd};
}
} // namespace poseidon::joystick_interface

#endif /* POSEIDON_JOYSTICK_INTERFACE_HPP */

