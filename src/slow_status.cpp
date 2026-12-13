#include "slow_status.hpp"
#include "robot.hpp"


void SlowStatus::apply(Robot& target) const
{
    target.get_statuses().add_slow();
}
