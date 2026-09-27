#include "rclcpp/rclcpp.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "geometry_msgs/msg/point.hpp"
#include <vector>

class point_subscriber: public rclcpp::Node
{
private:
    rclcpp::Subscription<visualization_msgs::msg::Marker>::SharedPtr subscription_;
    std::vector<geometry_msgs::msg::Point> points_;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr publisher_;
    int point_id;

public:
    explicit point_subscriber(const std::string& node_name);

private:
    void marker_callback(const visualization_msgs::msg::Marker::SharedPtr msg);

    void publish_points();
};
