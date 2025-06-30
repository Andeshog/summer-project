#include <rclcpp/rclcpp.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <spdlog/spdlog.h>
#include <sensor_msgs/msg/joy.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <vector>
#include <eigen3/Eigen/Dense>
#include <spdlog/spdlog.h>
#include "joystick_interface/joystick_interface.h"

JoystickInterface::JoystickInterface(const rclcpp::NodeOptions& options)
: Node("joystick_interface", options)
{
    y_distance_thrusters_ = this->declare_parameter<double>("y_distance_thrusters");
    surge_gain_ = this->declare_parameter<double>("surge_gain");
    yaw_gain_ = this->declare_parameter<double>("yaw_gain");
    left_thruster_direction_ = this->declare_parameter<int>("left_thruster_direction");
    right_thruster_direction_ = this->declare_parameter<int>("right_thruster_direction");
    
    calculate_b_matrix_inverse();

    rmw_qos_profile_t qos_profile { rmw_qos_profile_sensor_data };
    auto qos_sensor_data { rclcpp::QoS(
        rclcpp::QoSInitialization(qos_profile.history, 1), qos_profile) };
    joy_subscriber_ = this->create_subscription<sensor_msgs::msg::Joy>(
        "joy", 1, std::bind(&JoystickInterface::joy_callback, this,
        std::placeholders::_1));
    thruster_forces_publisher_ = this->create_publisher<std_msgs::msg::Float64MultiArray>(
        "thruster_forces", qos_sensor_data);
    
    spdlog::info("Joystick Interface has started");
}

void JoystickInterface::calculate_b_matrix_inverse()
{
    Eigen::Matrix2d b_matrix;
    b_matrix << 1.0, 1.0, y_distance_thrusters_, -y_distance_thrusters_;
    b_matrix_inverse_ = b_matrix.inverse();
}

std::vector<double> JoystickInterface::calculate_thrust(const double surge, const double yaw)
{
    Eigen::Vector2d tau { surge, yaw };
    Eigen::Vector2d thrust { b_matrix_inverse_ * tau };
    std::vector<double> thruster_forces { thrust[0] * left_thruster_direction_, 
                                          thrust[1] * right_thruster_direction_ };
    
    return thruster_forces;
}

void JoystickInterface::joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
{
    std_msgs::msg::Float64MultiArray thruster_forces_msg;
    double surge = msg->axes[1] * surge_gain_;
    double yaw = -msg->axes[3] * yaw_gain_;
    
    std::vector<double> thruster_forces { calculate_thrust(surge, yaw) };

    thruster_forces_msg.data = thruster_forces;

    thruster_forces_publisher_->publish(thruster_forces_msg);
}

RCLCPP_COMPONENTS_REGISTER_NODE(JoystickInterface)