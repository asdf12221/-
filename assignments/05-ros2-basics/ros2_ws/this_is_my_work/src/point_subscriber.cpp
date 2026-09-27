#include "point_subscriber.hpp"

point_subscriber::point_subscriber(const std::string& node_name) : Node(node_name), point_id(0)
{
    subscription_ = this->create_subscription<visualization_msgs::msg::Marker>("point_marker", 10, std::bind(&point_subscriber::marker_callback, this, std::placeholders::_1));
    publisher_ = this->create_publisher<visualization_msgs::msg::Marker>("point_visualization", 10);
}
void point_subscriber::publish_points()
{
    auto marker = visualization_msgs::msg::Marker();
    marker.header.frame_id = "map";
    marker.header.stamp = this->now();
    marker.ns = "subscribed_points";
    marker.id = point_id++;
    marker.type = visualization_msgs::msg::Marker::SPHERE_LIST;
    marker.action = visualization_msgs::msg::Marker::ADD;

    marker.scale.x = 0.3;
    marker.scale.y = 0.3;
    marker.scale.z = 0.0;

    marker.color.a = 1.0;
    marker.color.r = 0.0;
    marker.color.g = 1.0;
    marker.color.b = 0.0;

    for (auto& point : points_) 
    {
        marker.points.push_back(point);
    }
    
    publisher_->publish(marker);
}

void point_subscriber::marker_callback(const visualization_msgs::msg::Marker::SharedPtr msg)
{
    points_.push_back(msg->pose.position);
    publish_points();

    RCLCPP_INFO(this->get_logger(),"Received point: x=%.2f, y=%.2f, z=%.2f",msg->pose.position.x,msg->pose.position.y,msg->pose.position.z);
}