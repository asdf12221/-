#include "rclcpp/rclcpp.hpp"
#include "point_subscriber.hpp"
#include "point_publisher.hpp"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<point_subscriber>("point_subscriber");
    auto publisher = std::make_shared<point_publisher>("point_publisher");
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(publisher);
    executor.add_node(node);
    executor.spin();
    rclcpp::shutdown();
    return 0;
}