#include "transform_node.hpp"
TransformNode::TransformNode() : Node("transform_node")
{
    lidar_sub_ = this->create_subscription<jsk_recognition_msgs::msg::BoundingBoxArray>(
        "/lidar_box", 
        10,
        std::bind(&TransformNode::lidar_callback, this, std::placeholders::_1));

    imu_sub_ = this->create_subscription<jsk_recognition_msgs::msg::BoundingBoxArray>(
        "/imu_box", 
        10,
        std::bind(&TransformNode::imu_callback, this, std::placeholders::_1));

    transformed_pub_ = this->create_publisher<jsk_recognition_msgs::msg::BoundingBoxArray>(
        "/transformed_box",
        10);

    lidar_to_imu_R_ <<
        0.0, 1.0, 0.0,
        -1.0, 0.0, 0.0,
        0.0, 0.0, 1.0
    ;
    lidar_to_imu_T_ << -3.0, 0.0, 0.0;
}

void TransformNode::lidar_callback(const jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr msg)
{
    lidar_msg_ = msg;
    transform();
}
void TransformNode::imu_callback(const jsk_recognition_msgs::msg::BoundingBoxArray::SharedPtr msg)
{
    imu_msg_ = msg;
}

void TransformNode::transform()
{
    if (!lidar_msg_ || !imu_msg_)
    {
        return;
    }
    auto output_msg = std::make_unique<jsk_recognition_msgs::msg::BoundingBoxArray>();
    output_msg->header = imu_msg_->header;
    for (const auto& box : lidar_msg_->boxes)
    {
        jsk_recognition_msgs::msg::BoundingBox transformed_box = box;
        Eigen::Vector3d pos(box.pose.position.x, box.pose.position.y, box.pose.position.z);
        pos = lidar_to_imu_R_ * pos + lidar_to_imu_T_;
        transformed_box.pose.position.x = pos.x();
        transformed_box.pose.position.y = pos.y();
        transformed_box.pose.position.z = pos.z();
        transformed_box.header.stamp = output_msg->header.stamp;
        transformed_box.header.frame_id = output_msg->header.frame_id;
        output_msg->boxes.push_back(transformed_box);
    }
    transformed_pub_->publish(std::move(output_msg));
}







