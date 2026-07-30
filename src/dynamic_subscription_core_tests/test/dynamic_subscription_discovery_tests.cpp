// Copyright 2026 Nicholas Cabrera
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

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