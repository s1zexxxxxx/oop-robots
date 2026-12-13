#include "overload_status.hpp"
#include "status.hpp"
#include "robot.hpp"

void OverloadStatus::apply(Robot& target) const
{
    target.get_statuses().add_overload();
}
