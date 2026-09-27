#ifndef SPEED_CONTROLLER_HPP_
#define SPEED_CONTROLLER_HPP_

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

namespace speed_controller {

class ControlNode : public rclcpp::Node {
public:
    ControlNode(const rclcpp::NodeOptions & options);

private:
    // 订阅者和发布者
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr target_speed_sub_;
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr current_speed_sub_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr speed_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    // 回调函数
    void target_speed_callback(const std_msgs::msg::Float64::SharedPtr msg);
    void current_speed_callback(const std_msgs::msg::Float64::SharedPtr msg);
    void loop();

    // 控制器参数
    double kp = 0.1;
    double ki = 0.01;
    double dt = 0.1;

    // 控制器状态
    double v_target = 10.0;
    double v_current = 0.0;
    double integral_error = 0.0;
};

} // namespace speed_controller

#endif
