#ifndef THRUSTER_INTERFACE_NODE_H
#define THRUSTER_INTERFACE_NODE_H

#include <rclcpp/rclcpp.hpp>
#include <vector>
#include <cstdint>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <std_msgs/msg/int16_multi_array.hpp>
#include "thruster_interface/thruster_interface.h"

class ThrusterInterfaceNode : public rclcpp::Node
{
public:
    ThrusterInterfaceNode(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
private:
    void thruster_forces_callback(const std_msgs::msg::Float64MultiArray::SharedPtr msg);
    void watchdog_callback();

    rclcpp::Subscription<std_msgs::msg::Float64MultiArray>::SharedPtr thruster_forces_subscriber_;
    rclcpp::Publisher<std_msgs::msg::Int16MultiArray>::SharedPtr pwm_publisher_;
    std::unique_ptr<ThrusterInterface> thruster_interface_;

    std::vector<double> thruster_forces_;
    std::vector<std::uint16_t> pwm_out_;
    short num_thrusters_ { 2 };

    bool pwm_publish_ { false };

    bool watchdog_triggered_ { true };
    rclcpp::Duration watchdog_timeout_ { std::chrono::seconds(2) };
    rclcpp::Time last_msg_time_;
    rclcpp::TimerBase::SharedPtr watchdog_timer_;
};

#endif  // THRUSTER_INTERFACE_H
