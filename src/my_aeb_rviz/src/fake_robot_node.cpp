#include <memory>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"
class FakeRobotNode : public rclcpp::Node {
public:
    FakeRobotNode() : Node("fake_robot_node"), x_(0.0), y_(0.0), theta_(0.0) {
        // Subscribe to velocity commands
        cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
            "/cmd_vel", 10, std::bind(&FakeRobotNode::cmd_vel_callback, this, std::placeholders::_1));

        // Publisher for odometry data
        odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/odom", 10);

        // TF broadcaster
        tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);

        // Timer to update robot state and publish
        last_time_ = this->get_clock()->now();
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(50), std::bind(&FakeRobotNode::update_and_publish, this));
        
        RCLCPP_INFO(this->get_logger(), "Fake Robot node started.");
    }

private:
    void cmd_vel_callback(const geometry_msgs::msg::Twist::SharedPtr msg) {
        last_vel_ = *msg;
    }

    void update_and_publish() {
        auto current_time = this->get_clock()->now();
        double dt = (current_time - last_time_).seconds();

        // Simple kinematics
        double delta_x = last_vel_.linear.x * cos(theta_) * dt;
        double delta_y = last_vel_.linear.x * sin(theta_) * dt;
        double delta_theta = last_vel_.angular.z * dt;

        x_ += delta_x;
        y_ += delta_y;
        theta_ += delta_theta;

        // --- Publish TF Transform (odom -> base_link) ---
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = current_time;
        t.header.frame_id = "odom";
        t.child_frame_id = "base_link";
        t.transform.translation.x = x_;
        t.transform.translation.y = y_;
        t.transform.translation.z = 0.0;
        
        tf2::Quaternion q;
        q.setRPY(0, 0, theta_);
        t.transform.rotation.x = q.x();
        t.transform.rotation.y = q.y();
        t.transform.rotation.z = q.z();
        t.transform.rotation.w = q.w();

        tf_broadcaster_->sendTransform(t);

        // --- Publish Odometry Message ---
        nav_msgs::msg::Odometry odom_msg;
        odom_msg.header.stamp = current_time;
        odom_msg.header.frame_id = "odom";
        odom_msg.child_frame_id = "base_link";
        odom_msg.pose.pose.position.x = x_;
        odom_msg.pose.pose.position.y = y_;
        odom_msg.pose.pose.position.z = 0.0;
        odom_msg.pose.pose.orientation = t.transform.rotation;
        odom_msg.twist.twist = last_vel_;

        odom_pub_->publish(odom_msg);

        last_time_ = current_time;
    }

    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
    std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    double x_, y_, theta_;
    geometry_msgs::msg::Twist last_vel_;
    rclcpp::Time last_time_;
};

int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FakeRobotNode>());
    rclcpp::shutdown();
    return 0;
}