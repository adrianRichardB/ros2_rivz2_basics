#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int32.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "geometry_msgs/msg/point.hpp"

using namespace std::chrono_literals;

class AEBVisualizerNode : public rclcpp::Node
{
public:
    AEBVisualizerNode() : Node("aeb_visualizer_node")
    {
        // Publisher for the visualization markers
        marker_publisher_ = this->create_publisher<visualization_msgs::msg::Marker>("visualization_marker", 10);

        // Subscribers to the existing topics
        distanceSubscription_ = this->create_subscription<std_msgs::msg::Int32>(
            "distanceTopic", 10, std::bind(&AEBVisualizerNode::distance_callback, this, std::placeholders::_1));

        velocitySubscription_ = this->create_subscription<std_msgs::msg::Int32>(
            "velocityTopic", 10, std::bind(&AEBVisualizerNode::velocity_callback, this, std::placeholders::_1));

        alertSubscription_ = this->create_subscription<std_msgs::msg::Bool>(
            "alertTopic", 10, std::bind(&AEBVisualizerNode::alert_callback, this, std::placeholders::_1));

        // A timer to periodically publish the markers
        timer_ = this->create_wall_timer(100ms, std::bind(&AEBVisualizerNode::publish_markers, this));
    }

private:
    // Store the latest data from topics
    int32_t current_distance_ = 100;
    int32_t current_velocity_ = 10;
    bool aeb_alert_ = false;

    // Callbacks to update the stored data
    void distance_callback(const std_msgs::msg::Int32 &msg) { current_distance_ = msg.data; }
    void velocity_callback(const std_msgs::msg::Int32 &msg) { current_velocity_ = msg.data; }
    void alert_callback(const std_msgs::msg::Bool &msg) { aeb_alert_ = msg.data; }

    void publish_markers()
    {
        // 1. Create Vehicle Marker (a Cube)
        visualization_msgs::msg::Marker vehicle_marker;
        vehicle_marker.header.frame_id = "map";
        vehicle_marker.header.stamp = this->get_clock()->now();
        vehicle_marker.ns = "aeb_system";
        vehicle_marker.id = 0;
        vehicle_marker.type = visualization_msgs::msg::Marker::CUBE;
        vehicle_marker.action = visualization_msgs::msg::Marker::ADD;
        
        // Position the vehicle at the origin
        vehicle_marker.pose.position.x = 0;
        vehicle_marker.pose.position.y = 0;
        vehicle_marker.pose.position.z = 0;
        vehicle_marker.pose.orientation.w = 1.0;

        // Scale the vehicle
        vehicle_marker.scale.x = 2.0;
        vehicle_marker.scale.y = 1.0;
        vehicle_marker.scale.z = 1.0;

        // Set the color: RED if alert is active, GREEN otherwise
        if (aeb_alert_) {
            vehicle_marker.color.r = 1.0f;
            vehicle_marker.color.g = 0.0f;
            vehicle_marker.color.b = 0.0f;
        } else {
            vehicle_marker.color.r = 0.0f;
            vehicle_marker.color.g = 1.0f;
            vehicle_marker.color.b = 0.0f;
        }
        vehicle_marker.color.a = 1.0; // Don't forget to set the alpha!
        
        // 2. Create Object Marker (a Sphere)
        visualization_msgs::msg::Marker object_marker;
        object_marker.header.frame_id = "map";
        object_marker.header.stamp = this->get_clock()->now();
        object_marker.ns = "aeb_system";
        object_marker.id = 1;
        object_marker.type = visualization_msgs::msg::Marker::SPHERE;
        object_marker.action = visualization_msgs::msg::Marker::ADD;
        
        // Position the object based on the distance topic
        // We'll scale the distance down for better visualization
        object_marker.pose.position.x = static_cast<double>(current_distance_) / 10.0;
        object_marker.pose.position.y = 0;
        object_marker.pose.position.z = 0;
        object_marker.pose.orientation.w = 1.0;

        // Scale the object
        object_marker.scale.x = 1.0;
        object_marker.scale.y = 1.0;
        object_marker.scale.z = 1.0;

        // Set the color to blue
        object_marker.color.r = 0.0f;
        object_marker.color.g = 0.0f;
        object_marker.color.b = 1.0f;
        object_marker.color.a = 1.0;

        // 3. Create Text Marker for status
        visualization_msgs::msg::Marker text_marker;
        text_marker.header.frame_id = "map";
        text_marker.header.stamp = this->get_clock()->now();
        text_marker.ns = "aeb_system";
        text_marker.id = 2;
        text_marker.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
        text_marker.action = visualization_msgs::msg::Marker::ADD;

        // Position text above the vehicle
        text_marker.pose.position.x = 0;
        text_marker.pose.position.y = 0;
        text_marker.pose.position.z = 1.5;

        text_marker.scale.z = 0.5; // Text height
        text_marker.color.r = 1.0f;
        text_marker.color.g = 1.0f;
        text_marker.color.b = 1.0f;
        text_marker.color.a = 1.0;

        text_marker.text = aeb_alert_ ? "BRAKING!" : "Cruising";

        // Publish all markers
        marker_publisher_->publish(vehicle_marker);
        marker_publisher_->publish(object_marker);
        marker_publisher_->publish(text_marker);
    }

    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_publisher_;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr distanceSubscription_;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr velocitySubscription_;
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr alertSubscription_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<AEBVisualizerNode>());
    rclcpp::shutdown();
    return 0;
}