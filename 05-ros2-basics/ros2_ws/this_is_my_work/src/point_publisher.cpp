#include "point_publisher.hpp"

point_publisher::point_publisher(const std::string& node_name) : Node(node_name), point_id(0)
{
        srand(std::time(0));
        publisher_ = this->create_publisher<visualization_msgs::msg::Marker>("point_marker", 10);
        timer_ = this->create_wall_timer(500ms, std::bind(&point_publisher::timer_callback, this));
}
void point_publisher::timer_callback()
{
    auto marker = visualization_msgs::msg::Marker();
        
        marker.header.frame_id = "map";
        marker.header.stamp = this->now();
        marker.ns = "random_points";
        marker.id = point_id++;
        marker.type = visualization_msgs::msg::Marker::SPHERE;
        marker.action = visualization_msgs::msg::Marker::ADD;

        marker.pose.position.x = (float)(rand() % 100 - 50) / 10.0;
        marker.pose.position.y = (float)(rand() % 100 - 50) / 10.0;
        marker.pose.position.z = 0.0;
        
        marker.pose.orientation.x = 0.0;
        marker.pose.orientation.y = 0.0;
        marker.pose.orientation.z = 0.0;
        marker.pose.orientation.w = 1.0;
        
        marker.scale.x = 0.1;
        marker.scale.y = 0.1;
        marker.scale.z = 0.1;
        
        marker.color.a = 1.0; 
        marker.color.r = 0.0; 
        marker.color.g = 1.0; 
        marker.color.b = 0.0; 
        
        publisher_->publish(marker);
}

