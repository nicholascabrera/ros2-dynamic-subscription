#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

#include <dysubcpp/dysub.hpp>

using std::placeholders::_1;

class StringMonitor : public rclcpp::Node
{
public:

    StringMonitor()
    :
        Node("string_monitor")
    {
        dynamic_ = std::make_shared<dysubcpp::dysub>(this);

        dynamic_->create_dynamic_subscription<std_msgs::msg::String>(
            ".*",
            10,
            std::bind(&StringMonitor::topic_callback, this, _1));
    }


private:
    void topic_callback(const std_msgs::msg::String & msg) const
    {
        RCLCPP_INFO(
            rclcpp::get_logger("strings"),
            "%s",
            msg.data.c_str());
    }
    
    std::shared_ptr<dysubcpp::dysub> dynamic_;

};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<StringMonitor>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}