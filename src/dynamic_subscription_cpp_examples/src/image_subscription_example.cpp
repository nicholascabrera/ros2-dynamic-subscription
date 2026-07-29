#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>

#include <dysubcpp/dysub.hpp>

using std::placeholders::_1;

class ImageMonitor : public rclcpp::Node
{
public:

    ImageMonitor()
    :
        Node("image_monitor")
    {
        dynamic_ = std::make_shared<dysubcpp::dysub>(this);

        dynamic_->create_dynamic_subscription<sensor_msgs::msg::Image>(
            "/camera/.*/image_raw",
            10,
            std::bind(&ImageMonitor::topic_callback, this, _1));
    }


private:
    void topic_callback(const sensor_msgs::msg::Image & msg) const
    {
        RCLCPP_INFO(
            rclcpp::get_logger("example"),
            "Received image: %ux%u",
            msg.width,
            msg.height);
    }

    std::shared_ptr<dysubcpp::dysub> dynamic_;

};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<ImageMonitor>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}