#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class CameraPublisher : public rclcpp::Node
{
public:
  CameraPublisher()
  : Node("camera_publisher")
  {
    /* ---------- Parameters ---------- */
    // declare_parameter<int>("width", 640);
    // declare_parameter<int>("height", 480);
    // declare_parameter<double>("fps", 30.0);
    int width  = 320;
    int height = 240;
    double fps = 10.0;

    /* ---------- Open the camera ---------- */
    cap_.open("/dev/video0", cv::CAP_V4L2);
    if (!cap_.isOpened()) {
      RCLCPP_FATAL(get_logger(), "Could not open /dev/video0");
      throw std::runtime_error("Camera open failed");
    }
    cap_.set(cv::CAP_PROP_BUFFERSIZE, 1);
    cap_.set(cv::CAP_PROP_FOURCC,
      cv::VideoWriter::fourcc('B','G','R','3'));
    cap_.set(cv::CAP_PROP_FRAME_WIDTH , width);
    cap_.set(cv::CAP_PROP_FRAME_HEIGHT, height);
    cap_.set(cv::CAP_PROP_FPS, fps);

    auto qos = rclcpp::QoS(rclcpp::KeepLast(1))
                 .best_effort()
                 .durability_volatile();

    pub_ = create_publisher<sensor_msgs::msg::Image>("image_raw", qos);

    auto period = std::chrono::milliseconds(static_cast<int>(1000.0 / fps));
    timer_ = create_wall_timer(period,
              std::bind(&CameraPublisher::grab_and_publish, this));

    RCLCPP_INFO(get_logger(),
      "Camera publisher initialised (%dx%d @ %.1f FPS)", width, height, fps);
  }

private:
  void grab_and_publish()
  {
    cv::Mat frame;
    cap_.grab();
    cap_.retrieve(frame);

    std_msgs::msg::Header header;
    header.stamp = get_clock()->now();
    auto msg = cv_bridge::CvImage(header, "bgr8", frame).toImageMsg();

    pub_->publish(*msg);
  }

  cv::VideoCapture cap_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CameraPublisher>());
  rclcpp::shutdown();
  return 0;
}