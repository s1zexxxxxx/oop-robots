#include <stdexcept>
#include "slow_status.hpp"
#include "robot.hpp"



SlowStatus::SlowStatus(int turns) : turns_(turns)
{
    if (turns <= 0)
        throw std::invalid_argument("Slow duration must be positive");
}

void SlowStatus::apply(Robot& target) const
{
    target.get_statuses().add(*this);
}

Status* SlowStatus::clone() const
{
    return new SlowStatus(*this);
}

bool SlowStatus::merge_with(const Status& other)
{
    const auto* slow = dynamic_cast<const SlowStatus*>(&other);
    if (!slow)
        return false;

    turns_ += slow->turns_;
    return true;
}

bool SlowStatus::can_move() const
{
    return turns_ == 0;
}

int SlowStatus::on_turn_end()
{
    if (turns_ > 0)
        --turns_;
    return 0;
}

bool SlowStatus::is_expired() const
{
    return turns_ == 0;
}

StatusState SlowStatus::get_state() const
{
    return {StatusType::Slow, turns_};
}
