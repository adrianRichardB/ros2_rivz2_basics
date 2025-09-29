#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int32.hpp"
using namespace std::chrono_literals;

class AEB_Contol_node : public rclcpp::Node
{
    public:
    AEB_Contol_node() : Node("bool_publisher")
    {
        boolPublisher_ = this->create_publisher<std_msgs::msg::Bool>(
            "alertTopic", 10);
        distanceSubscription_ = this->create_subscription<std_msgs::msg::Int32>("distanceTopic", 10,
                                                                                std::bind(&AEB_Contol_node::timer_callback_distance, this, std::placeholders::_1));

        velocitySubscription_ = this->create_subscription<std_msgs::msg::Int32>("velocityTopic", 10,
                                                                                std::bind(&AEB_Contol_node::timer_callback_velocity, this, std::placeholders::_1));
        timer_ = this->create_wall_timer(
            500ms, std::bind(&AEB_Contol_node::calculateIfBrake, this));
    }

private:
    bool braking_active_ = false;
    void timer_callback_distance(const std_msgs::msg::Int32 &msg)
    {
        // calculate the whatever or fallback to false
        // std_msgs::msg::Int32 distance = distanceSubscription_->this.
        distance_ = msg.data;

        
        // boolPublisher_->publish()
    }

    void timer_callback_velocity(const std_msgs::msg::Int32 &msg)
    {
        // calculate the whatever or fallback to false
        // std_msgs::msg::Int32 distance = distanceSubscription_->this.

        velocity_ = msg.data;
        // boolPublisher_->publish()
    }
void calculateIfBrake()
{
    RCLCPP_INFO(this->get_logger(), "Distance: '%zu', Velocity: '%zu'", distance_, velocity_);

    double ttc = 100.0; // Default to a very safe Time-to-Collision

    // Only calculate TTC if we are moving towards the object
    if (velocity_ > 0) {
        ttc = static_cast<double>(distance_) / velocity_;
    }

    // --- Latching Logic ---
    // Condition to START braking: TTC is too low, and we aren't already braking.
    if (ttc < 3.0 && !braking_active_) {
        RCLCPP_INFO(this->get_logger(), "Engaging AEB! TTC is %.2f s", ttc);
        braking_active_ = true;
    }
    // Condition to STOP braking: We are braking, and the object is now a safe distance away.
    // We use a distance check here because TTC is not useful when stopped.
    else if (braking_active_ && distance_ > 25) {
        RCLCPP_INFO(this->get_logger(), "Disengaging AEB. Object is at a safe distance.");
        braking_active_ = false;
    }

    auto msg = std_msgs::msg::Bool();
    msg.data = braking_active_;
    boolPublisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "Sending out alert from AEB: '%s'", msg.data ? "true" : "false");
}
    // the variables for subscribing and publishing
    // let's listen to the velcity and the distance object and find the ttc distance / speed apparently
    // making a publisher for true/false for if aeb needs to be involved
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr boolPublisher_;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr distanceSubscription_;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr velocitySubscription_;
    rclcpp::TimerBase::SharedPtr timer_;
    size_t velocity_;
    size_t distance_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<AEB_Contol_node>());
    return 0;
    rclcpp::shutdown();
}