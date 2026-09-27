#include "my_fifth_work/current_simulator.hpp"

CurrentSimulator::CurrentSimulator()
: Node("current_simulator") 
{
    // 发布 /current_speed
    pub_ = this->create_publisher<std_msgs::msg::Float64>("/current_speed", 10);

    // 订阅 /cmd_throttle
    sub_ = this->create_subscription<std_msgs::msg::Float64>(
        "/cmd_throttle", 10,
        std::bind(&CurrentSimulator::throttle_callback, this, std::placeholders::_1)
    );

    // 定时循环
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(int(dt*1000)),
        std::bind(&CurrentSimulator::timer_callback, this)
    );
}

void CurrentSimulator::throttle_callback(const std_msgs::msg::Float64::SharedPtr msg){
    throttle_ = msg->data; 
}

void CurrentSimulator::timer_callback(){
    //速度随油门变化
    current_ += throttle_ * dt;    
    if (current_ > 10.0) current_ = 10.0;  
    if (current_ < 0.0) current_ = 0.0;    

    std_msgs::msg::Float64 msg;
    msg.data = current_;
    pub_->publish(msg);

    RCLCPP_INFO(this->get_logger(), "current_speed = %.2f, throttle = %.2f", current_, throttle_);
}
