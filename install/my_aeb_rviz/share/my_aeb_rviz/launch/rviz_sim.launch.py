import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pkg_share = get_package_share_directory('my_aeb_rviz')
    urdf_path = os.path.join(pkg_share, 'urdf', 'simple_bot.urdf')

    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[{'robot_description': open(urdf_path).read()}]
    )

    fake_robot_node = Node(
        package='my_aeb_rviz',
        executable='fake_robot_node',
        output='screen'
    )

    aeb_controller_node = Node(
        package='my_aeb_rviz',
        executable='aeb_controller_node',
        output='screen'
    )

    # THIS IS LIKELY THE MISSING PART
    fake_obstacle_node = Node(
        package='my_aeb_rviz',
        executable='fake_obstacle_node',
        output='screen'
    )

    rviz_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen'
    )

    # Make sure all 5 nodes are in this list
    return LaunchDescription([
        robot_state_publisher,
        fake_robot_node,
        aeb_controller_node,
        fake_obstacle_node,
        rviz_node
    ])