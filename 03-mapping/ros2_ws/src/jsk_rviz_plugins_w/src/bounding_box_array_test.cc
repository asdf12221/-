#include <jsk_recognition_msgs/msg/bounding_box_array.hpp>
#include <rclcpp/rclcpp.hpp>

using namespace std::chrono_literals;

class MinimalPublisher : public rclcpp::Node
{
public:
  MinimalPublisher()
    : Node("minimal_publisher")
  {
    publisher_ = this->create_publisher<jsk_recognition_msgs::msg::BoundingBoxArray>(
      "bounding_box_array", 10);
    timer_ = this->create_wall_timer(
      500ms, std::bind(&MinimalPublisher::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto message = jsk_recognition_msgs::msg::BoundingBoxArray();

    message.header.stamp = this->get_clock()->now();
    message.header.frame_id = "map";

    for (int i = 0; i < 10; i++) {
      jsk_recognition_msgs::msg::BoundingBox box;
      box.header.frame_id = "map";
      box.dimensions.x = 0.5;
      box.dimensions.y = 1.0;
      box.dimensions.z = 2.0;
      box.pose.position.x = i;
      box.pose.position.y = 0;
      box.pose.position.z = 0;
      box.label = i%4;
      message.boxes.push_back(box);
    }

    publisher_->publish(message);
  }
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<jsk_recognition_msgs::msg::BoundingBoxArray>::SharedPtr publisher_;
};

int
main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MinimalPublisher>());
  rclcpp::shutdown();
  return 0;
}
