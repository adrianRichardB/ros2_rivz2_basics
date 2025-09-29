cmake_minimum_required(VERSION 3.8)
project(my_aeb_rviz)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)

# Add executable for the AEB controller node
add_executable(aeb_control_node src/aeb_control_node.cpp)
ament_target_dependencies(aeb_control_node rclcpp std_msgs)

# Add executable for the vehicle node
add_executable(vehicle_node src/vehicle_node.cpp)
ament_target_dependencies(vehicle_node rclcpp std_msgs)

# Add executable for the object detection node
add_executable(object_detection_node src/object_detection_node.cpp)
ament_target_dependencies(object_detection_node rclcpp std_msgs)

# Add executable for the visualizer node
add_executable(aeb_visualizer_node src/aeb_visualizer_node.cpp)
ament_target_dependencies(aeb_visualizer_node rclcpp std_msgs visualization_msgs)

# Install the executables
install(TARGETS
  aeb_control_node
  vehicle_node
  object_detection_node
  aeb_visualizer_node
  DESTINATION lib/${PROJECT_NAME}
)

# --- THIS IS THE NEW, IMPORTANT PART ---
# Install the launch and config files
install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()