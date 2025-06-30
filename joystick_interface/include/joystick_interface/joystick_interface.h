#ifndef JOYSTICK_INTERFACE_H
#define JOYSTICK_INTERFACE_H

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <eigen3/Eigen/Dense>

struct JoystickConfig
{
    double y_distance_thrusters { 0.5 }; // y-distance from origin to thrusters in meters
    double surge_gain { 1.0 };
    double yaw_gain { 1.0 };
    int left_thruster_direction { 1 };
    int right_thruster_direction { 1 };
};

class JoystickInterface : public rclcpp::Node
{
public:
    JoystickInterface(const rclcpp::NodeOptions& options = rclcpp::NodeOptions(),
                      const JoystickConfig& config = JoystickConfig());
private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg);
    void calculate_b_matrix_inverse();
    std::vector<double> calculate_thrust(const double surge, const double yaw);

    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_subscriber_;
    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr thruster_forces_publisher_;

    double y_distance_thrusters_;
    double surge_gain_;
    double yaw_gain_;
    int left_thruster_direction_;
    int right_thruster_direction_;
    Eigen::Matrix2d b_matrix_inverse_;
};

#endif  // JOYSTICK_INTERFACE_H