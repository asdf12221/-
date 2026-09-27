#include "rclcpp/rclcpp.hpp"
#include "my_fifth_work/speed_controller.hpp"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto controller_node = std::make_shared<speed_controller::ControlNode>(rclcpp::NodeOptions());
    rclcpp::spin(controller_node);
    rclcpp::shutdown();
    return 0;
}
