#include <gtest/gtest.h>

#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/string.hpp>

#include <dysublib/dysub.hpp>

#include <atomic>
#include <chrono>


using namespace std::chrono_literals;

TEST(DynamicSubscription, SubscribesToMultipleTopics)
{
    rclcpp::init(0, nullptr);


    auto node =
        std::make_shared<rclcpp::Node>(
            "multiple_topics_test");


    auto a =
        node->create_publisher<std_msgs::msg::String>(
            "/robot1/status",
            10);

    auto b =
        node->create_publisher<std_msgs::msg::String>(
            "/robot2/status",
            10);



    std::atomic<int> count{0};


    dysublib::dysub dynamic(node);


    auto sub =
        dynamic.create_dynamic_subscription<std_msgs::msg::String>(
            "/robot.*/status",
            10,
            [&](auto &)
            {
                count++;
            });


    for(int i = 0; i < 100 && count < 2; i++)
    {
        std_msgs::msg::String msg;

        a->publish(msg);

        b->publish(msg);


        rclcpp::spin_some(node);

        std::this_thread::sleep_for(
            10ms);
    }


    EXPECT_EQ(count, 2);


    rclcpp::shutdown();
}