#include "safety_ert_pkg/safety_alert_node.hpp"

safety_alert_node::safety_alert_node():Node("safety_alert_node")
{
    subscriber_ = this->create_subscription<vision_msgs::msg::Detection2DArray>(
        "/model/detections",
        10,
        std::bind(&safety_alert_node::detection_callback, this, std::placeholders::_1));
    publisher_ = this->create_publisher<std_msgs::msg::Bool>("/system/stop_alert", 10);
    wall_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),
        std::bind(&safety_alert_node::timer_callback, this));
}

void safety_alert_node::detection_callback(const vision_msgs::msg::Detection2DArray::SharedPtr msg)
{
    for(auto &detection : msg->detections)
    {
        for(auto &result : detection.results)
        {
            if(result.hypothesis.class_id == "person")
            {
                if(detection.bbox.size_y > 150.0)
                {
                    is_danger_ = true;
                    return;
                }
            }
        }
    }
}

void safety_alert_node::timer_callback()
{
    std_msgs::msg::Bool danger_msg;
    danger_msg.data = is_danger_;
    publisher_->publish(danger_msg);
    is_danger_ = false;
}