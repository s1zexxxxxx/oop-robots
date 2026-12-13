#include <stdexcept>
#include "shield_status.hpp"
#include "robot.hpp"


ShieldStatus::ShieldStatus(int amount) : amount_(amount)
{ 
    if(amount_ <= 0)
        throw std::invalid_argument("amount must be positive");
}

void ShieldStatus::apply(Robot& target) const
{
    target.get_statuses().add_shield(amount_);
}

