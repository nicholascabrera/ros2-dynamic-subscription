#pragma once

#include "subscription_base.hpp"

#include <rclcpp/rclcpp.hpp>

#include <regex>
#include <string>
#include <unordered_map>
#include <memory>
#include <functional>


namespace dysublib
{


template<typename MessageT>
class DynamicSubscription :
    public SubscriptionBase
{

public:

    using MessageCallback =
        std::function<void(const MessageT &)>;


    DynamicSubscription(
        rclcpp::Node::SharedPtr node,
        std::string topic_regex,
        rclcpp::QoS qos,
        MessageCallback callback)
        :
        node_(std::move(node)),
        topic_regex_(std::move(topic_regex)),
        regex_(topic_regex_),
        qos_(std::move(qos)),
        callback_(std::move(callback))
    {

    }


    void update() override
    {
        auto topics =
            node_->get_topic_names_and_types();


        for(const auto & [topic, types] : topics)
        {
            if(!matches(topic, types))
            {
                continue;
            }


            if(subscriptions_.find(topic) != subscriptions_.end())
            {
                continue;
            }


            subscribe(topic);
        }
    }


private:

    bool matches(
        const std::string & topic,
        const std::vector<std::string> & types)
    {

        if(!std::regex_match(topic, regex_))
        {
            return false;
        }


        auto expected_type =
            rosidl_generator_traits::name<MessageT>();


        for(const auto & type : types)
        {
            if(type == expected_type)
            {
                return true;
            }
        }


        return false;
    }


    void subscribe(
        const std::string & topic)
    {

        RCLCPP_INFO(
            node_->get_logger(),
            "dysub: subscribing to %s",
            topic.c_str());


        subscriptions_[topic] =
            node_->create_subscription<MessageT>(
                topic,
                qos_,
                callback_);
    }


private:

    rclcpp::Node::SharedPtr node_;


    std::string topic_regex_;

    std::regex regex_;


    rclcpp::QoS qos_;


    MessageCallback callback_;


    std::unordered_map<
        std::string,
        typename rclcpp::Subscription<MessageT>::SharedPtr>
        subscriptions_;

};


}