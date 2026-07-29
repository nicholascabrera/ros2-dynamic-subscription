#include "dysublib/dysub.hpp"


namespace dysublib
{


dysub::dysub(
    rclcpp::Node::SharedPtr node,
    std::chrono::milliseconds discovery_period)
    :
    node_(std::move(node))
{

    timer_ =
        node_->create_wall_timer(
            discovery_period,
            [this]()
            {
                update();
            });
}



void dysub::update()
{
    for(auto & subscription : subscriptions_)
    {
        subscription->update();
    }
}


}