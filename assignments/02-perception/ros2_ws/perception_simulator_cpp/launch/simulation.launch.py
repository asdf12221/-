from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():

    return LaunchDescription([
        Node(
            package='perception_simulator_cpp', 
            executable='detector_node',         
            name='detector_node',          
            output='screen'
        ),
    ])