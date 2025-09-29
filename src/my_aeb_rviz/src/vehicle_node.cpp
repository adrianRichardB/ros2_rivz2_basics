#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int32.hpp"
using namespace std::chrono_literals;

class VehicleNode : public rclcpp::Node
{
    public:
    VehicleNode() : Node("vehicle_node"), currentVelocity_(10) // in m/s because why not
    {

        velocity_publisher_ = this->create_publisher<std_msgs::msg::Int32>(
            "velocityTopic", 10); // std::bind(&VehicleNode::timer_callback_distance, this, std::placeholders::_1)
        timer_ = this->create_wall_timer(500ms, std::bind(&VehicleNode::timer_callback_distance, this));
                should_break_subscription_ = this->create_subscription<std_msgs::msg::Bool>("alertTopic", 10, std::bind(&VehicleNode::respondToAlert, this, std::placeholders::_1));

    };


private:
    void timer_callback_distance()
    {
        std_msgs::msg::Int32 speed_msg;
        speed_msg.data = static_cast<int32_t>(currentVelocity_);
            RCLCPP_INFO(this->get_logger(), "Publishing for velocity: '%d'", speed_msg.data);

        velocity_publisher_->publish(speed_msg);
    }
    void respondToAlert(std_msgs::msg::Bool msg)
    {
             RCLCPP_INFO(this->get_logger(), "Listening for alert from AEB vehicle: '%s'", msg.data ? "true" : "false");

        bool shouldStop = msg.data;
        if (shouldStop)
        {
            currentVelocity_ = 0;
        }
        else
        {
            currentVelocity_ = 10;
        }
    }
    // variables again
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr velocity_publisher_;
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr should_break_subscription_;
    size_t currentVelocity_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<VehicleNode>());
    return 0;
    rclcpp::shutdown();
}