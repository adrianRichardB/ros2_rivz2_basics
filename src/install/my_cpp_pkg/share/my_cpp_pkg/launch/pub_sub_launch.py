from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    """Generates the launch description for starting publisher and subscriber nodes."""
    
    # Create the launch description object.
    ld = LaunchDescription()

    # Define the publisher node.
    publisher_node = Node(
        package="my_cpp_pkg",          # The name of your package
        executable="aeb_control_node",    # The name of your publisher executable
        name="aeb_node"        # A custom name for the node in the ROS graph
    )

    # Define the subscriber node.
    subscriber_node = Node(
        package="my_cpp_pkg",
        executable="object_detection_node",
        name="onject_detection_node"
    )

    third_node = Node(
        package="my_cpp_pkg",
        executable="vehicle_controller_node",
        name="vechile_detection_node"
    )
    # Add the nodes to the launch description.
    ld.add_action(publisher_node)
    ld.add_action(subscriber_node)
    ld.add_action(third_node)

    return ld