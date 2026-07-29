#include <gtest/gtest.h>

#include <rclcpp/rclcpp.hpp>

#include <std_msgs/msg/string.hpp>

#include <dysublib/dysub.hpp>

#include <atomic>
#include <chrono>


using namespace std::chrono_literals;


TEST(DynamicSubscription, DiscoversTopicAfterCreation)
{
    rclcpp::init(0, nullptr);


    auto node =
        std::make_shared<rclcpp::Node>(
            "dysub_discovery_test");


    dysublib::dysub dynamic(
        node,
        50ms);


    std::atomic<bool> received{false};


    auto sub =
        dynamic.create_dynamic_subscription<
            std_msgs::msg::String>(
                "/dynamic_topic",
                10,
                [&](const auto &)
                {
                    received = true;
                });


    auto publisher =
        node->create_publisher<
            std_msgs::msg::String>(
                "/dynamic_topic",
                10);



    auto start =
        node->now();


    while(
        !received &&
        (node->now() - start).seconds() < 5.0)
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