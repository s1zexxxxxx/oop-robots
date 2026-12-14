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
    target.get_statuses().add(*this);
}

Status* BurningStatus::clone() const
{
    return new BurningStatus(*this);
}

bool BurningStatus::merge_with(const Status& other)
{
    const auto* burning = dynamic_cast<const BurningStatus*>(&other);
    if (!burning)
        return false;

    turns_ += burning->turns_;
    return true;
}

int BurningStatus::on_turn_end()
{
    if (turns_ == 0)
        return 0;

    --turns_;
    return kBurnDamagePerTurn;
}

bool BurningStatus::is_expired() const
{
    return turns_ == 0;
}

StatusState BurningStatus::get_state() const
{
    return {StatusType::Burning, turns_};
}
