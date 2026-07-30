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

#pragma once

#include "dynamic_subscription.hpp"

#include <rclcpp/rclcpp.hpp>

#include <vector>
#include <memory>


namespace dysublib
{


class dysub
{

public:


    explicit dysub(
        rclcpp::Node::SharedPtr node,
        std::chrono::milliseconds discovery_period =
            std::chrono::milliseconds(1000));


    ~dysub() = default;



    template<typename MessageT>
    std::shared_ptr<DynamicSubscription<MessageT>>
    create_dynamic_subscription(
        const std::string & regex,
        const rclcpp::QoS & qos,
        typename DynamicSubscription<MessageT>::MessageCallback callback)
    {

        auto subscription =
            std::make_shared<
                DynamicSubscription<MessageT>>(
                    node_,
                    regex,
                    qos,
                    std::move(callback));


        subscriptions_.push_back(subscription);


        return subscription;
    }



    template<typename MessageT>
    std::shared_ptr<DynamicSubscription<MessageT>>
    create_dynamic_subscription(
        const std::string & regex,
        size_t depth,
        typename DynamicSubscription<MessageT>::MessageCallback callback)
    {

        return create_dynamic_subscription<MessageT>(
            regex,
            rclcpp::QoS(depth),
            std::move(callback));
    }



private:

    void update();


private:

    rclcpp::Node::SharedPtr node_;


    rclcpp::TimerBase::SharedPtr timer_;


    std::vector<
        std::shared_ptr<SubscriptionBase>>
        subscriptions_;

};


}