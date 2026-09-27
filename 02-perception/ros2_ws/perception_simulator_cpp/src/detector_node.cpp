#include <chrono>
#include <string>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "vision_msgs/msg/detection2_d_array.hpp"
#include "vision_msgs/msg/detection2_d.hpp"
#include "vision_msgs/msg/bounding_box2_d.hpp"
#include "vision_msgs/msg/object_hypothesis_with_pose.hpp"

using namespace std::chrono_literals;

/**
 * @class DetectorNode
 * @brief 一个模拟的AI检测节点，周期性发布 vision_msgs::msg::Detection2DArray
 */
class DetectorNode : public rclcpp::Node
{
public:
    DetectorNode()
    : Node("detector_node"), counter_(0)
    {
        // 创建发布者
        publisher_ = this->create_publisher<vision_msgs::msg::Detection2DArray>(
            "/model/detections", 10);
        
        // 创建一个500ms的定时器
        timer_ = this->create_wall_timer(
            500ms, std::bind(&DetectorNode::timer_callback, this));
        
        RCLCPP_INFO(this->get_logger(), "Fake C++ Detector Node started. Publishing to /model/detections...");
    }

private:
    /**
     * @brief 定时器回调函数，用于发布模拟数据
     */
    void timer_callback()
    {
        auto msg = vision_msgs::msg::Detection2DArray();
        msg.header.stamp = this->get_clock()->now();
        msg.header.frame_id = "camera_frame";

        // --- 模拟逻辑 ---
        if (counter_ % 10 < 5)
        {
            // 场景1：模拟检测到“安全”行人（框高度=80.0）
            RCLCPP_INFO(this->get_logger(), "Simulating: SAFE person detected (size_y=80.0)");
            msg.detections.push_back(create_fake_detection("person", 80.0));
        }
        else
        {
            // 场景2：模拟检测到“危险”行人（框高度=200.0）
            RCLCPP_INFO(this->get_logger(), "Simulating: DANGER person detected (size_y=200.0)");
            msg.detections.push_back(create_fake_detection("person", 200.0));
        }

        // 模拟一个“干扰项”需要过滤
        msg.detections.push_back(create_fake_detection("car", 120.0));

        // 发布消息
        publisher_->publish(msg);
        
        counter_++;
    }

    /**
     * @brief 辅助函数：创建一个 Detection2D 消息
     */
    vision_msgs::msg::Detection2D create_fake_detection(const std::string& class_name, double size_y)
    {
        vision_msgs::msg::Detection2D detection;

        // 1. 类别假设 (Hypothesis)
        vision_msgs::msg::ObjectHypothesisWithPose hypothesis;
        hypothesis.hypothesis.class_id = class_name;
        hypothesis.hypothesis.score = 0.95; 
        detection.results.push_back(hypothesis);

        // 2. 边界框 (Bounding Box)
        vision_msgs::msg::BoundingBox2D bbox;
        bbox.center.position.x = 200.0; 
        bbox.center.position.y = 150.0; 
        bbox.size_x = size_y * 0.6;   
        bbox.size_y = size_y;        
        detection.bbox = bbox;

        return detection;
    }

    
    rclcpp::Publisher<vision_msgs::msg::Detection2DArray>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    size_t counter_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<DetectorNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}