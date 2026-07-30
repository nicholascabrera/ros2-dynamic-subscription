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

#include <chrono>
#include <random>
#include <string>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"


class RandomRobotPublisher : public rclcpp::Node
{
public:

    RandomRobotPublisher()
    : Node("random_robot_publisher"),
      rng_(std::random_device{}())
    {
        robot_count_ = std::uniform_int_distribution<int>(4,7)(rng_);

        RCLCPP_INFO(
            get_logger(),
            "Spawning %d robots",
            robot_count_
        );


        for(int i = 1; i <= robot_count_; i++)
        {
            auto topic = "/robot_" + std::to_string(i) + "/status";

            publishers_.push_back(
                create_publisher<std_msgs::msg::String>(
                    topic,
                    10
                )
            );

            topics_.push_back(topic);
        }


        timer_ = create_wall_timer(
            std::chrono::seconds(1),
            std::bind(
                &RandomRobotPublisher::publish,
                this
            )
        );
    }


private:

    void publish()
    {
        for(size_t i = 0; i < publishers_.size(); i++)
        {
            std_msgs::msg::String msg;

            msg.data =
                "Robot " +
                std::to_string(i + 1) +
                " status: OK";


            publishers_[i]->publish(msg);
        }
    }


    std::vector<
        rclcpp::Publisher<std_msgs::msg::String>::SharedPtr
    > publishers_;

    std::vector<std::string> topics_;

    int robot_count_;

    std::mt19937 rng_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    rclcpp::spin(
        std::make_shared<RandomRobotPublisher>()
    );

    rclcpp::shutdown();
    return 0;
}