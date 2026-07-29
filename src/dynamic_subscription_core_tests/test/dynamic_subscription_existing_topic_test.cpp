#include <gtest/gtest.h>

#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/string.hpp>

#include <dysublib/dysub.hpp>

#include <atomic>
#include <chrono>


using namespace std::chrono_literals;

TEST(DynamicSubscription, FindsExistingTopic)
{
    rclcpp::init(0, nullptr);


    auto node =
        std::make_shared<rclcpp::Node>(
            "existing_topic_test");


    auto publisher =
        node->create_publisher<
            std_msgs::msg::String>(
                "/existing_topic",
                10);


    dysublib::dysub dynamic(
        node,
        50ms);


    std::atomic<bool> received{false};


    auto sub =
        dynamic.create_dynamic_subscription<
            std_msgs::msg::String>(
                "/existing_topic",
                10,
                [&](const auto &)
                {
                    received = true;
                });


    for(int i = 0; i < 100 && !received; i++)
    {
        std_msgs::msg::String msg;

        msg.data = "hello";

        publisher->publish(msg);

        rclcpp::spin_some(node);

        std::this_thread::sleep_for(
            10ms);
    }


    EXPECT_TRUE(received);


    rclcpp::shutdown();
}