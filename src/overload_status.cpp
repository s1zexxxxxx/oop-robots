#include "overload_status.hpp"
#include "status.hpp"
#include "robot.hpp"

void OverloadStatus::apply(Robot& target) const
{
    target.get_statuses().add(*this);
}

Status* OverloadStatus::clone() const
{
    return new OverloadStatus(*this);
}

bool OverloadStatus::merge_with(const Status& other)
{
    return dynamic_cast<const OverloadStatus*>(&other) != nullptr;
}

bool OverloadStatus::allow_ability_use()
{
    if (!active_)
        return true;

    active_ = false;
    return false;
}

bool OverloadStatus::is_expired() const
{
    return !active_;
}

StatusState OverloadStatus::get_state() const
{
    return {StatusType::Overload, active_ ? 1 : 0};
}
