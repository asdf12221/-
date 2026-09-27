#include<rclcpp/rclcpp.hpp>
#include<std_msgs/msg/bool.hpp>
#include <vision_msgs/msg/detection2_d_array.hpp>

class safety_alert_node:public rclcpp::Node
{
public:
    safety_alert_node();

private:
    rclcpp::Subscription<vision_msgs::msg::Detection2DArray>::SharedPtr subscriber_;
    void detection_callback(const vision_msgs::msg::Detection2DArray::SharedPtr msg);

    bool is_danger_ = false;

    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr wall_timer_;

    void timer_callback();
};