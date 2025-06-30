#include "thruster_interface/thruster_interface.h"
#include <vector>
#include <cstdint>
#include <pigpiod_if2.h>
#include <spdlog/spdlog.h>
#include <format>
#include <ranges>
#include <algorithm>

ThrusterInterface::ThrusterInterface(
    short thruster_pin_left,
    short thruster_pin_right,
    const std::vector<std::vector<double>>& poly_coeffs)
    : thruster_pin_left_(thruster_pin_left),
      thruster_pin_right_(thruster_pin_right),
      poly_coeffs_(poly_coeffs)
    {
        pi_ = pigpio_start(nullptr, nullptr);
	if (pi_ < 0)
	{
	    std::runtime_error(std::format("ERROR: Could not connect to pigpio daemon : {}", strerror(errno)));
	}
	send_data_to_escs(std::vector<std::uint16_t>(num_thrusters_, idle_pwm_value_)); // Arm thrusters
    }

ThrusterInterface::~ThrusterInterface()
{
    if (pi_ >= 0)
    {
        send_data_to_escs(std::vector<std::uint16_t>(num_thrusters_, idle_pwm_value_));
	    pigpio_stop(pi_);
        spdlog::info("PiGPIO stopped successfully.");
    }
}

std::vector<std::uint16_t> ThrusterInterface::interpolate_forces_to_pwm(
    const std::vector<double>& thruster_forces)
{
    auto pwm_view = thruster_forces | std::views::transform(to_kg) |
                    std::views::transform([this](double force_in_kg)
		    {
		        return force_to_pwm(force_in_kg);
		    });
    return std::vector<std::uint16_t>(pwm_view.begin(), pwm_view.end());
}

std::uint16_t ThrusterInterface::force_to_pwm(
    double force)
{
    if (force < 0) return pwm_from_poly(force, poly_coeffs_[LEFT]);
    else if (force > 0) return pwm_from_poly(force, poly_coeffs_[RIGHT]);
    else return idle_pwm_value_;
}

std::uint16_t ThrusterInterface::pwm_from_poly(
    double force,
    const std::vector<double>& coeffs)
{
    return static_cast<std::uint16_t>(coeffs[0] * std::pow(force, 3) +
		                      coeffs[1] * std::pow(force, 2) +
				      coeffs[2] * force + coeffs[3]);
}

void ThrusterInterface::send_data_to_escs(
    const std::vector<std::uint16_t>& thruster_pwm_array)
{
    if (thruster_pwm_array.size() != num_thrusters_)
    {
        spdlog::warn("Number of PWM commands does not match number of thrusters: {} vs {}", thruster_pwm_array.size(), num_thrusters_);
        return;
    }
    set_servo_pulsewidth(pi_, thruster_pin_left_, thruster_pwm_array[0]);
    set_servo_pulsewidth(pi_, thruster_pin_right_, thruster_pwm_array[1]);
}

std::vector<std::uint16_t> ThrusterInterface::drive_thrusters(
    const std::vector<double>& thruster_forces)
{
    // add mapping here so it can be configured
    std::vector<std::uint16_t> thruster_pwm_array =
        interpolate_forces_to_pwm(thruster_forces);
    std::uint16_t pwm_min { 1100 };
    std::uint16_t pwm_max { 1900 };
    std::ranges::for_each(thruster_pwm_array,
                          [=](std::uint16_t& pwm)
                          { pwm = std::clamp(pwm, pwm_min, pwm_max); });

    try {
	send_data_to_escs(thruster_pwm_array);
    } catch (const std::exception& e) {
        spdlog::error("ERROR: Failed to send PWM values : {}", e.what());
    } catch (...) {
        spdlog::error("ERROR: Failed to send PWM values - Unknown exception");
    }

    return thruster_pwm_array;
}
