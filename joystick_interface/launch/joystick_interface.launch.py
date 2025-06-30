from os import path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description() -> LaunchDescription:
    config = [
        path.join(
            get_package_share_directory(package_name="joystick_interface"),
            "config",
            "config.yaml",
        ),
    ]

    joystick_interface_node = Node(
        package="joystick_interface",
        executable="joystick_interface",
        name="joystick_interface_node",
        output="screen",
        parameters=config,
    )

    joy_node = Node(
        package="joy",
        executable="joy_node",
        name="joy_node",
        output="screen",
    )

    return LaunchDescription([joystick_interface_node, joy_node])