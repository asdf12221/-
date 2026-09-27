cmake_minimum_required(VERSION 3.16)
project(jsk_rviz_plugins_w)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ament_cmake_auto REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Widgets)
ament_auto_find_build_dependencies()

qt5_wrap_cpp(MOC_FILES include/bounding_box_array_display.hh)

set(SOURCE_FILES
    src/bounding_box_array_display.cc
    include/bounding_box_array_display.hh
    ${MOC_FILES}
    )

ament_auto_add_library(${PROJECT_NAME} SHARED
    ${SOURCE_FILES}
    )
target_link_libraries(${PROJECT_NAME}
    rviz_common::rviz_common
    Qt5::Widgets
    )
target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_definitions(${PROJECT_NAME} PUBLIC "PLUGINLIB__DISABLE_BOOST_FUNCTIONS")
target_compile_definitions(${PROJECT_NAME} PRIVATE "OBJECT_DETECTION_PLUGINS_BUILDING_LIBRARY")

pluginlib_export_plugin_description_file(rviz_common plugins_description.xml)

ament_auto_add_executable(tester src/bounding_box_array_test.cc)

if(BUILD_TESTING)
    find_package(ament_lint_auto REQUIRED)
    ament_lint_auto_find_test_dependencies()
endif()

install(
    FILES ${PROJECT_BINARY_DIR}/compile_commands.json
    DESTINATION ${PROJECT_SOURCE_DIR}
    )

ament_auto_package(INSTALL_TO_SHARE icons)
