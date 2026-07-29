#pragma once

namespace dysublib
{

class SubscriptionBase
{

public:

    virtual ~SubscriptionBase() = default;


    virtual void update() = 0;

};

}