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