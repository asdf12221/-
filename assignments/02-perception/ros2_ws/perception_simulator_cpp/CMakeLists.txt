cmake_minimum_required(VERSION 3.8)
project(perception_simulator_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(vision_msgs REQUIRED)

# 添加可执行文件
add_executable(detector_node src/detector_node.cpp)

# 链接依赖
ament_target_dependencies(detector_node
  "rclcpp"
  "vision_msgs"
)

# 安装可执行文件
install(TARGETS
  detector_node
  DESTINATION lib/${PROJECT_NAME}
)

# 安装 Launch 文件
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()
