#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include <chrono>

using namespace std::chrono_literals;

class FakeObstacleNode : public rclcpp::Node {
public:
    FakeObstacleNode() : Node("fake_obstacle_node") {
        publisher_ = this->create_publisher<sensor_msgs::msg::LaserScan>("/scan", 10);
        timer_ = this->create_wall_timer(
            100ms, std::bind(&FakeObstacleNode::timer_callback, this));
        RCLCPP_INFO(this->get_logger(), "Fake Obstacle node started. Publishing to /scan.");
    }

private:
    void timer_callback() {
        auto msg = sensor_msgs::msg::LaserScan();
        msg.header.stamp = this->get_clock()->now();
        msg.header.frame_id = "base_link"; // The scan is relative to the robot's front
        msg.angle_min = -0.5; // rad
        msg.angle_max = 0.5;  // rad
        msg.angle_increment = 0.1; // rad
        msg.range_min = 0.1; // m
        msg.range_max = 10.0; // m
        
        // Simulate a wall 3 meters in front of the robot
        // The number of points in the scan is (max - min) / increment
        int num_readings = 11;
        msg.ranges.resize(num_readings);
        for (int i = 0; i < num_readings; ++i) {
            msg.ranges[i] = 3.0; // All points detect an object at 3.0 meters
        }
                RCLCPP_INFO(this->get_logger(), "Fake Obstacle node started. Publishing to /scan.");

        publisher_->publish(msg);
    }

    rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FakeObstacleNode>());
    rclcpp::shutdown();
    return 0;
}