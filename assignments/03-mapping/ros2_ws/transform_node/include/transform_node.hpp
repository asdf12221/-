#ifndef TRANSFORM_NODE_HPP
#define TRANSFORM_NODE_HPP

#include <rclcpp/rclcpp.hpp>
#include <jsk_recognition_msgs/msg/bounding_box_array.hpp>
#include <eigen3/Eigen/Dense>

class TransformNode : public rclcpp::Node
{
public:
    TransformNode();

private:

    rclcpp::Subscription<jsk_recognition_msgs::msg::BoundingBoxArray>::SharedPtr lidar_sub_;
    rclcpp::Subscription<jsk_recognition_msgs::msg::BoundingBoxArray>::SharedPtr imu_sub_;
    rclcpp::Publisher<jsk_recognition_msgs::msg::BoundingBoxArray>::SharedPtr transformed_pub_;

    void lidar_callback(const jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr msg);
    void imu_callback(const jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr msg);    

    void transform();

    jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr lidar_msg_;
    jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr imu_msg_;

    Eigen::Matrix3d lidar_to_imu_R_;
    Eigen::Vector3d lidar_to_imu_T_;
};
#endif // TRANSFORM_NODE_HPP
