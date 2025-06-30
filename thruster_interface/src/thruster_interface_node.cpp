#include <rclcpp/rclcpp.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include "thruster_interface/thruster_interface_node.h"
#include "thruster_interface/thruster_interface.h"
#include <spdlog/spdlog.h>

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

    short thruster_pin_left { static_cast<short>( this->declare_parameter<int>("thruster_pin_left") ) };
    short thruster_pin_right { static_cast<short>( this->declare_parameter<int>("thruster_pin_right") ) };

    std::vector<std::vector<double>> poly_coeffs;
    std::vector<double> left { this->declare_parameter<std::vector<double>>("coeffs.LEFT") };
    std::vector<double> right { this->declare_parameter<std::vector<double>>("coeffs.RIGHT") };
    poly_coeffs.push_back(left);
    poly_coeffs.push_back(right);

    thruster_interface_ = std::make_unique<ThrusterInterface>(thruster_pin_left, thruster_pin_right, poly_coeffs);

    spdlog::info("Thruster Interface has started");
}

void ThrusterInterfaceNode::thruster_forces_callback(const std_msgs::msg::Float64MultiArray::SharedPtr msg)
{
    thruster_forces_ = msg->data;
    thruster_interface_->drive_thrusters(thruster_forces_);
}

RCLCPP_COMPONENTS_REGISTER_NODE(ThrusterInterfaceNode)
