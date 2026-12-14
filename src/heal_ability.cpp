#include <stdexcept>
#include "heal_ability.hpp"
#include "robot.hpp"



HealAbility::HealAbility(int healing_amount, int energy_cost) :
    healing_amount_(healing_amount), energy_cost_(energy_cost)
    {
        if(healing_amount_ <= 0)
            throw std::invalid_argument("healing_amount must be positive");
        if(energy_cost_ <= 0)
            throw std::invalid_argument("energy_cost must be positive");
    }

int HealAbility::get_energy_cost() const
{
    return energy_cost_;
}

void HealAbility::upgrade()
{
    healing_amount_ += kHealingBonusPerUpgrade;
}

bool HealAbility::can_apply(const Robot& user, Position) const
{
    if(user.is_alive() && user.get_health() < user.get_max_health())
        return true;
    return false;
}

void HealAbility::apply(Robot& user, Position)
{
    user.heal(healing_amount_);
}

AbilityType HealAbility::get_type() const
{
    return AbilityType::Heal;
}

Ability* HealAbility::clone() const
{
    return new HealAbility(*this);
}

AbilityState HealAbility::get_state() const
{
    return {get_type(), energy_cost_, healing_amount_, 0};
}

