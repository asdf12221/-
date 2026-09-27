#pragma once
#include "rclcpp/rclcpp.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "geometry_msgs/msg/point.hpp"
#include <chrono>
#include <ctime>
#include <cstdlib>
using namespace std::chrono_literals;

class point_publisher: public rclcpp::Node
{
private:
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    int point_id;

public:
    explicit point_publisher(const std::string& node_name);

    void timer_callback();
};
