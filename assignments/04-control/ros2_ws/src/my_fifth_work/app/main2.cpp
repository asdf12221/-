#include "rclcpp/rclcpp.hpp"
#include "my_fifth_work/current_simulator.hpp"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CurrentSimulator>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
