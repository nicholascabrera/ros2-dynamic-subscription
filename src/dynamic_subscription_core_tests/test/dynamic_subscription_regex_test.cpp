#include <gtest/gtest.h>

#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/string.hpp>

#include <dysublib/dysub.hpp>

#include <atomic>
#include <chrono>


using namespace std::chrono_literals;

TEST(DynamicSubscription, RegexMatchesOnlyCorrectTopics)
{
    rclcpp::init(0, nullptr);


    auto node =
        std::make_shared<rclcpp::Node>(
            "regex_test");


    auto front =
        node->create_publisher<
            std_msgs::msg::String>(
                "/camera/front",
                10);


    auto rear =
        node->create_publisher<
            std_msgs::msg::String>(
                "/camera/rear",
                10);


    auto lidar =
        node->create_publisher<
            std_msgs::msg::String>(
                "/lidar",
                10);



    std::atomic<int> count{0};


    dysublib::dysub dynamic(
        node,
        50ms);


    auto sub =
        dynamic.create_dynamic_subscription<
            std_msgs::msg::String>(
                "/camera/.*",
                10,
                [&](const auto &)
                {
                    count++;
                });



    for(int i = 0; i < 100 && count < 2; i++)
    {
        std_msgs::msg::String msg;

        msg.data = "test";


        front->publish(msg);

        rear->publish(msg);

        lidar->publish(msg);


        rclcpp::spin_some(node);

        std::this_thread::sleep_for(
            10ms);
    }


    EXPECT_EQ(count, 2);


    rclcpp::shutdown();
}