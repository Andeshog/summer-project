#include <rclcpp/rclcpp.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <std_msgs/msg/int16_multi_array.hpp>
#include "thruster_interface/thruster_interface_node.h"
#include "thruster_interface/thruster_interface.h"
#include <spdlog/spdlog.h>
#include <cstdint>
#include <vector>

ThrusterInterfaceNode::ThrusterInterfaceNode(
    const rclcpp::NodeOptions& options)
    : Node("thruster_interface_node", options)
{
    rmw_qos_profile_t qos_profile { rmw_qos_profile_sensor_data };
    auto qos_sensor_data { rclcpp::QoS(
        rclcpp::QoSInitialization(qos_profile.history, 1), qos_profile) };

    thruster_forces_subscriber_ = 
        this->create_subscription<std_msgs::msg::Float64MultiArray>(
            "thruster_forces", qos_sensor_data, std::bind(&ThrusterInterfaceNode::thruster_forces_callback, this, 
                std::placeholders::_1));

    pwm_publisher_ =
        this->create_publisher<std_msgs::msg::Int16MultiArray>(
            "pwm_out", 1);

    pwm_publish_ = this->declare_parameter<bool>("pwm_publish");

    short thruster_pin_left { static_cast<short>( this->declare_parameter<int>("thruster_pin_left") ) };
    short thruster_pin_right { static_cast<short>( this->declare_parameter<int>("thruster_pin_right") ) };

    std::vector<std::vector<double>> poly_coeffs;
    std::vector<double> left { this->declare_parameter<std::vector<double>>("coeffs.LEFT") };
    std::vector<double> right { this->declare_parameter<std::vector<double>>("coeffs.RIGHT") };
    poly_coeffs.push_back(left);
    poly_coeffs.push_back(right);

    thruster_interface_ = std::make_unique<ThrusterInterface>(thruster_pin_left, thruster_pin_right, poly_coeffs);
    
    short watchdog_rate { static_cast<short>( this->declare_parameter<int>("watchdog_loop_rate") ) };
    
    watchdog_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(1000 / watchdog_rate),
        std::bind(&ThrusterInterfaceNode::watchdog_callback, this));
    last_msg_time_ = this->now();

    spdlog::info("Thruster Interface has started");
}

void ThrusterInterfaceNode::thruster_forces_callback(const std_msgs::msg::Float64MultiArray::SharedPtr msg)
{
    thruster_forces_ = msg->data;
    thruster_forces_[0] *= -1;
    thruster_forces_[1] *= -1;
    last_msg_time_ = this->now();
    watchdog_triggered_ = false;
    pwm_out_ = thruster_interface_->drive_thrusters(thruster_forces_);
    if (pwm_publish_)
    {
        std_msgs::msg::Int16MultiArray pwm_msg;
        pwm_msg.data = std::vector<std::int16_t>(pwm_out_.begin(), pwm_out_.end());
        pwm_publisher_->publish(pwm_msg);
    }
}

void ThrusterInterfaceNode::watchdog_callback() {
    auto now = this->now();
    if ((now - last_msg_time_) >= watchdog_timeout_ && !watchdog_triggered_) {
        thruster_forces_.assign(num_thrusters_, 0.0);
        thruster_interface_->drive_thrusters(thruster_forces_);
        watchdog_triggered_ = true;
        spdlog::warn("Watchdog triggered, all thrusters set to 0.0");
    }
}

RCLCPP_COMPONENTS_REGISTER_NODE(ThrusterInterfaceNode)
