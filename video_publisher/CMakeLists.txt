cmake_minimum_required(VERSION 3.12)
project(video_publisher)

# ROS 2
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(image_transport REQUIRED)
find_package(cv_bridge REQUIRED)

# OpenCV (the v4l2 backend talks to libcamera automatically)
find_package(OpenCV REQUIRED)

add_executable(video_publisher src/video_publisher.cpp)
ament_target_dependencies(video_publisher
  rclcpp
  sensor_msgs
  image_transport
  cv_bridge
  OpenCV
)

install(TARGETS video_publisher
  DESTINATION lib/${PROJECT_NAME})
ament_package()
