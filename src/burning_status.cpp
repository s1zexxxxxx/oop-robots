#include <stdexcept>
#include "burning_status.hpp"
#include "robot.hpp"


BurningStatus::BurningStatus(int turns) : turns_(turns)
{ 
    if(turns_ <= 0)
        throw std::invalid_argument("turns must be positive");
}

void BurningStatus::apply(Robot& target) const
{
    target.get_statuses().add_burning(turns_);
}

