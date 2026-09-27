#ifndef CURRENT_SIMULATOR_HPP_
#define CURRENT_SIMULATOR_HPP_

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class CurrentSimulator : public rclcpp::Node {
public:
    CurrentSimulator();

private:
    void throttle_callback(const std_msgs::msg::Float64::SharedPtr msg);
    void timer_callback();

    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_;
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr sub_;
    rclcpp::TimerBase::SharedPtr timer_;

    double current_ = 0.0;  
    double throttle_ = 0.0;
    const double dt = 0.1;   
};

#endif
