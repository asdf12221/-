import launch
import launch_ros

def generate_launch_description():
        action_node_publisher = launch_ros.actions.Node(
            package='this_is_my_work',
            executable='my_node',
            name='point_publisher'
        )
        action_node_subscriber = launch_ros.actions.Node(
            package='this_is_my_work',
            executable='my_node',
            name='point_subscriber'
        )
        action_node_rviz2 = launch_ros.actions.Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', '/root/my_work/this_is_my_work/config/rviz2/default.rviz']
        )

        return launch.LaunchDescription([
            action_node_publisher,
            action_node_subscriber,
            action_node_rviz2
        ])
