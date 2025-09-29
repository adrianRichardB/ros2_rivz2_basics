import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pkg_share = get_package_share_directory('my_aeb_rviz')
    urdf_path = os.path.join(pkg_share, 'urdf', 'simple_bot.urdf')
    pkg_name = "my_aeb_rviz"
    object_detection_node = Node(
        package=pkg_name,
        executable='object_detection_node',
        name='object_detection_node',
        output='screen'
    )
    
    # Node for the Vehicle
    vehicle_node = Node(
        package=pkg_name,
        executable='vehicle_node',
        name='vehicle_node',
        output='screen'
    )
    
    # Node for the AEB Controller
    aeb_control_node = Node(
        package=pkg_name,
        executable='aeb_control_node',
        name='aeb_control_node',
        output='screen'
    )

    # Node for the Visualizer
    aeb_visualizer_node = Node(
        package=pkg_name,
        executable='aeb_visualizer_node',
        name='aeb_visualizer_node',
        output='screen'
    )
    
    # RViz2 Node
    rviz_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', "aeb_config.rviz"],
        output='screen'
    )

    return LaunchDescription([
        object_detection_node,
        vehicle_node,
        aeb_control_node,
        aeb_visualizer_node,
        rviz_node
    ])