#include "dysubcpp/dysub.hpp"

namespace dysubcpp
{

dysub::dysub(rclcpp::Node * node)
:
core_(
    std::make_shared<dysublib::dysub>(
        rclcpp::Node::SharedPtr(
            node,
            [](rclcpp::Node *) {}
        )
    )
)
{

}

} // namespace dysubcpp