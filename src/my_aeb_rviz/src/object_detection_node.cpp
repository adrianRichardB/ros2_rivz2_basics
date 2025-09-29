#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int32.hpp"
using namespace std::chrono_literals;

class ObjectDetectionNode : public rclcpp::Node
{
    public:
    ObjectDetectionNode() : Node("object_detection"), count_(1000)
    {
        distance_publisher_ = this->create_publisher<std_msgs::msg::Int32>("distanceTopic", 10);
        velocitySubscription_ = this->create_subscription<std_msgs::msg::Int32>("velocityTopic", 10,
                                                                                std::bind(&ObjectDetectionNode::timer_callback_distance, this, std::placeholders::_1));
        // timer_ = this->create_wall_timer(500ms, std::bind(&ObjectDetectionNode::timer_callback_distance, this));
    };


private:
    void timer_callback_distance(std_msgs::msg::Int32 msg)
    {
        std_msgs::msg::Int32 distance_msg;

        distance_msg.data = count_ - msg.data;
        count_ = distance_msg.data;
    RCLCPP_INFO(this->get_logger(), "Publishing for distance: '%d'", distance_msg.data);

        distance_publisher_->publish(distance_msg);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr distance_publisher_;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr velocitySubscription_;

    int32_t count_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<ObjectDetectionNode>());
    return 0;
    rclcpp::shutdown();
}