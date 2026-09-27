#include "my_fifth_work/speed_controller.hpp"
#include <algorithm>

namespace speed_controller {

ControlNode::ControlNode(const rclcpp::NodeOptions & options)
: Node("speed_controller", options) 
{
    // 参数声明和获取
    this->declare_parameter<double>("kp", 0.1);
    this->declare_parameter<double>("ki", 0.01);
    this->get_parameter("kp", kp);
    this->get_parameter("ki", ki);

    // 订阅目标速度
    target_speed_sub_ = this->create_subscription<std_msgs::msg::Float64>(
        "/target_speed", 10,
        std::bind(&ControlNode::target_speed_callback, this, std::placeholders::_1)
    );

    // 订阅当前速度
    current_speed_sub_ = this->create_subscription<std_msgs::msg::Float64>(
        "/current_speed", 10,
        std::bind(&ControlNode::current_speed_callback, this, std::placeholders::_1)
    );

    // 发布油门控制
    speed_pub_ = this->create_publisher<std_msgs::msg::Float64>("/cmd_throttle", 10);

    // 定时循环
    timer_ = this->create_wall_timer(
        std::chrono::duration<double>(dt),
        std::bind(&ControlNode::loop, this)
    );
}

void ControlNode::target_speed_callback(const std_msgs::msg::Float64::SharedPtr msg)
{
    v_target = msg->data;
}

void ControlNode::current_speed_callback(const std_msgs::msg::Float64::SharedPtr msg)
{
    v_current = msg->data;
}

void ControlNode::loop()
{
    double error = v_target - v_current;
    integral_error += error * dt;

    // 积分抗饱和
    const double INTEGRAL_LIMIT = 5.0;
    integral_error = std::clamp(integral_error, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);

    // PI 控制计算
    double u = kp * error + ki * integral_error;

    // 限制输出 0~1
    u = std::clamp(u, 0.0, 1.0);

    // 发布油门控制
    auto msg = std_msgs::msg::Float64();
    msg.data = u;
    speed_pub_->publish(msg);

    // 日志
    RCLCPP_INFO(this->get_logger(), 
        "Target=%.2f, Current=%.2f, Throttle=%.2f (P=%.2f, I=%.2f)",
        v_target, v_current, u, kp * error, ki * integral_error);
}

} // namespace speed_controller
