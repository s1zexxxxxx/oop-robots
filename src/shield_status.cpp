#include <stdexcept>
#include <algorithm>
#include "shield_status.hpp"
#include "robot.hpp"


ShieldStatus::ShieldStatus(int amount) : amount_(amount)
{ 
    if(amount_ <= 0)
        throw std::invalid_argument("amount must be positive");
}

void ShieldStatus::apply(Robot& target) const
{
    target.get_statuses().add(*this);
}

Status* ShieldStatus::clone() const
{
    return new ShieldStatus(*this);
}

int ShieldStatus::absorb_damage(int damage)
{
    if (damage <= 0)
        return 0;

    const int absorbed = std::min(damage, amount_);
    amount_ -= absorbed;
    return damage - absorbed;
}

bool ShieldStatus::is_expired() const
{
    return amount_ == 0;
}

StatusState ShieldStatus::get_state() const
{
    return {StatusType::Shield, amount_};
}
