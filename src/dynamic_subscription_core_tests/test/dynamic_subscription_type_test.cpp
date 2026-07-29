#include <gtest/gtest.h>

#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/string.hpp>

#include <dysublib/dysub.hpp>

#include <atomic>
#include <chrono>


using namespace std::chrono_literals;

#include <std_msgs/msg/int32.hpp>


TEST(DynamicSubscription, IgnoresWrongMessageType)
{
    rclcpp::init(0, nullptr);


    auto node =
        std::make_shared<rclcpp::Node>(
            "type_test");


    auto publisher =
        node->create_publisher<
            std_msgs::msg::String>(
                "/sensor",
                10);


    std::atomic<bool> received{false};


    dysublib::dysub dynamic(node);


    auto sub =
        dynamic.create_dynamic_subscription<
            std_msgs::msg::Int32>(
                "/sensor",
                10,
                [&](const auto &)
                {
                    received = true;
                });



    for(int i = 0; i < 50; i++)
    {
        std_msgs::msg::String msg;

        msg.data = "wrong type";


        publisher->publish(msg);


        rclcpp::spin_some(node);


        std::this_thread::sleep_for(
            10ms);
    }


    EXPECT_FALSE(received);


    rclcpp::shutdown();
}