#pragma once

#include <memory>
#include <string>
#include <functional>

#include <rclcpp/rclcpp.hpp>

#include <dysublib/dysub.hpp>


namespace dysubcpp
{

class dysub
{
public:

    explicit dysub(rclcpp::Node * node);


    template<typename MessageT>
    auto create_dynamic_subscription(
        const std::string & regex,
        size_t queue_size,
        std::function<void(const MessageT &)> callback)
    {
        return core_->create_dynamic_subscription<MessageT>(
            regex,
            queue_size,
            callback);
    }


private:

    std::shared_ptr<dysublib::dysub> core_;

};

} // namespace dysubcpp