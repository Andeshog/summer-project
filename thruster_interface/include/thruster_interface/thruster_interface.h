#ifndef THRUSTER_INTERFACE_H
#define THRUSTER_INTERFACE_H

#include <vector>
#include <cstdint>

enum PolySide
{
    LEFT = 0,
    RIGHT = 1
};	

class ThrusterInterface
{
public:
    ~ThrusterInterface();
    ThrusterInterface(
        short thruster_pin_left, 
	    short thruster_pin_right, 
	    const std::vector<std::vector<double>>& poly_coeffs);

    std::vector<std::uint16_t> drive_thrusters(
        const std::vector<double>& thruster_forces);

private:
    short thruster_pin_left_ { };
    short thruster_pin_right_ { };
    std::vector<std::vector<double>> poly_coeffs_;
    int pi_ { };
    static constexpr std::uint16_t idle_pwm_value_ { 1500 };
    static constexpr size_t num_thrusters_ {2};

    std::vector<std::uint16_t> interpolate_forces_to_pwm(
        const std::vector<double>& thruster_forces);
    std::uint16_t force_to_pwm(
        double force);
    std::uint16_t pwm_from_poly(
        double force, 
	    const std::vector<double>& coeffs);
    void send_data_to_escs(
        const std::vector<std::uint16_t>& thruster_pwm_array);

    static constexpr double to_kg(double force) { return force / 9.81; }
};

#endif
