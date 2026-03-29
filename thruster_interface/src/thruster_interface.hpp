#ifndef POSEIDON_THRUSTER_INTERFACE_HPP
#define POSEIDON_THRUSTER_INTERFACE_HPP

#include <types.hpp>
#include <array>
#include <cmath>
#include <cstdint>
#include <algorithm>

namespace poseidon::thruster_interface
{
using namespace poseidon::common;

static constexpr uint16_t port = 12345;
static constexpr short pin_left = 27;
static constexpr short pin_right = 23;

static constexpr uint16_t idle_pwm = 1500;
static constexpr uint16_t pwm_min = 1100;
static constexpr uint16_t pwm_max = 1900;

// Polynomial coefficients: ax^3 + bx^2 + cx + d
// LEFT = negative side of force curve, RIGHT = positive side
static constexpr std::array<double, 4> poly_left  {7.35916, 47.58976, 199.18339, 1460.57483};
static constexpr std::array<double, 4> poly_right {3.84262, -31.64647, 160.76665, 1539.18791};

constexpr double to_kg(double force_n) { return force_n / 9.81; }

inline uint16_t pwm_from_poly(double force_kg, const std::array<double, 4>& c)
{
    return static_cast<uint16_t>(
        c[0] * std::pow(force_kg, 3) +
        c[1] * std::pow(force_kg, 2) +
        c[2] * force_kg + c[3]);
}

inline uint16_t force_to_pwm(double force_n)
{
    double kg = to_kg(force_n);
    if (kg < 0.0)      return pwm_from_poly(kg, poly_left);
    else if (kg > 0.0)  return pwm_from_poly(kg, poly_right);
    else                 return idle_pwm;
}

struct PwmOutput
{
    uint16_t left{idle_pwm};
    uint16_t right{idle_pwm};
};

inline PwmOutput commands_to_pwm(const types::ActuatorCommands& cmds)
{
    uint16_t left  = std::clamp(force_to_pwm(cmds.port_cmd), pwm_min, pwm_max);
    uint16_t right = std::clamp(force_to_pwm(cmds.std_cmd),  pwm_min, pwm_max);
    return {left, right};
}

} // namespace poseidon::thruster_interface

#endif // POSEIDON_THRUSTER_INTERFACE_HPP
