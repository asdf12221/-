cmake_minimum_required(VERSION 3.9.0)
project(template)

#------------------------------------------------------
# set compiler configs
# ------------------------------------------------------

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE "Release")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS "-std=c++17 -O3 -march=native -fPIC -pthread")

# ------------------------------------------------------
# find package and dependencies
# ------------------------------------------------------

find_package(ament_cmake_auto REQUIRED)
find_package(Eigen3 REQUIRED)
ament_auto_find_build_dependencies()
include_directories(include)

# ------------------------------------------------------
# generate executable and libraries
# ------------------------------------------------------

add_executable(transform_node
        transform_node.cpp
        src/transform_node.cpp
)
ament_target_dependencies(transform_node
        Eigen3
        jsk_recognition_msgs
        rclcpp
)

# ------------------------------------------------------
# install
# ------------------------------------------------------

install(
FILES ${PROJECT_BINARY_DIR}/compile_commands.json
DESTINATION ${PROJECT_SOURCE_DIR}
)
install(
TARGETS transform_node
DESTINATION lib/${PROJECT_NAME}
)

ament_auto_package()


# ------------------------------------------------------
# end of CMakeLists.txt
# ------------------------------------------------------
