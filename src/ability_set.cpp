#include <cstddef>
#include "ability_set.hpp"


AbilitySet::AbilitySet() : heal_(kInitialHealingAmount, kHealingEnergyCost), teleport_(kTeleportEnergyCost),
    area_attack_(kAreaAttackEnergyCost, kAreaAttackDamage), ranged_attack_(kRangedAttackEnergyCost, kRangedAttackDamage)
    { }


bool AbilitySet::has(AbilityType type) const
{
    std::size_t index = static_cast<std::size_t>(type);
    if(index >= unlocked_.size())
        return false;
    return unlocked_[index];
}

bool AbilitySet::unlock(AbilityType type)
{
    std::size_t index = static_cast<std::size_t>(type);
    if(index >= unlocked_.size())
        return false;
    if(unlocked_[index] == true)
        return false;
    unlocked_[index] = true;
    return true;
}

Ability* AbilitySet::get(AbilityType type)
{
    if(!has(type))
        return nullptr;
    
    switch (type)
    {
    case AbilityType::Heal:
        return &heal_;
    case AbilityType::Teleport:
        return &teleport_;
    case AbilityType::RangedAttack:
        return &ranged_attack_;
    case AbilityType::AreaAttack:
        return &area_attack_;
    default:
        return nullptr;
    }
}
