#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include <algorithm> // For std::min_element

// Let's rename this node to better reflect its new job
class AebControllerNode : public rclcpp::Node {
public:
    AebControllerNode() : Node("aeb_controller_node") {
        // This publisher sends commands to move the robot
        cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        // This subscriber listens for sensor data
        scan_subscriber_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "/scan", 10, std::bind(&AebControllerNode::scan_callback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "AEB Controller node started.");
    }

private:
    void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg) {
        // Find the closest distance reading from the LIDAR
        float min_dist = *std::min_element(msg->ranges.begin(), msg->ranges.end());

        auto command = geometry_msgs::msg::Twist();
        
        // If the closest obstacle is less than 1.5 meters, BRAKE!
        if (min_dist < 1.5) {
            command.linear.x = 0.0; // Set forward speed to 0
            RCLCPP_INFO(this->get_logger(), "Obstacle too close (%.2fm)! BRAKING!", min_dist);
        } else {
            command.linear.x = 0.5; // Otherwise, drive forward
            RCLCPP_INFO(this->get_logger(), "Path clear (%.2fm). Moving forward.", min_dist);
        }

        cmd_vel_publisher_->publish(command);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_subscriber_;
};

int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);
    // Remember to spin the new class name
    rclcpp::spin(std::make_shared<AebControllerNode>());
    rclcpp::shutdown();
    return 0;
}