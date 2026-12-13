#ifndef ABILITY_SET_HPP
#define ABILITY_SET_HPP
#include <array>
#include "ability_type.hpp"
#include "heal_ability.hpp"
#include "teleport_ability.hpp"
#include "areaattack_ability.hpp"
#include "rangedattack_ability.hpp"

class AbilitySet {
    HealAbility heal_;
    TeleportAbility teleport_;
    AreaAttackAbility area_attack_;
    RangedAttackAbility ranged_attack_;

    static constexpr int kAbilityCount = 4;
    static constexpr int kInitialHealingAmount = 30;
    static constexpr int kHealingEnergyCost = 10;
    static constexpr int kTeleportEnergyCost = 20;
    static constexpr int kRangedAttackEnergyCost = 15;
    static constexpr int kRangedAttackDamage = 25;
    static constexpr int kAreaAttackEnergyCost = 20;
    static constexpr int kAreaAttackDamage = 15;

    std::array<bool, kAbilityCount> unlocked_{};
public:
    AbilitySet();

    bool has(AbilityType type) const;
    bool unlock(AbilityType type);
    Ability* get(AbilityType type);
};

#endif
