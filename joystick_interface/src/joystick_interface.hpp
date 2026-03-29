#ifndef POSEIDON_JOYSTICK_INTERFACE_HPP
#define POSEIDON_JOYSTICK_INTERFACE_HPP

#include <cstdint>
#include <string_view>
#include <types.hpp>

namespace poseidon::joystick_interface
{
using namespace poseidon::common;

static constexpr uint16_t port = 12345;
static constexpr std::string_view ip = "192.168.39.158";
static constexpr double surge_gain = 29.0;
static constexpr double yaw_gain = 10.0;

constexpr types::ActuatorCommands calculate_thrust(const types::LoadVector& tau)
{
    auto port_cmd = 0.5 * tau.surge_force + tau.yaw_moment; 
    auto stb_cmd = 0.5 * tau.surge_force - tau.yaw_moment;
    return {.port_cmd = -port_cmd, .std_cmd = stb_cmd};
}
} // namespace poseidon::joystick_interface

#endif /* POSEIDON_JOYSTICK_INTERFACE_HPP */

