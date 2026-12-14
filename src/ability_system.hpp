#ifndef ABILITY_SYSTEM_HPP
#define ABILITY_SYSTEM_HPP

#include "position.hpp"
#include "ability_type.hpp"
#include "ability_state.hpp"

class GameField;
class Robot;
class RobotManager;
class Ability;

class AbilitySystem{
    GameField& field_;
    RobotManager& robot_manager_;

    static constexpr int kInitialHealingAmount = 30;
    static constexpr int kHealingEnergyCost = 10;
    static constexpr int kTeleportEnergyCost = 20;
    static constexpr int kRangedAttackEnergyCost = 15;
    static constexpr int kRangedAttackDamage = 25;
    static constexpr int kAreaAttackEnergyCost = 20;
    static constexpr int kAreaAttackDamage = 15;
public:
    AbilitySystem(GameField& field, RobotManager& robot_manager);
    bool try_use(Robot& user, Ability& ability, Position target);
    bool unlock(Robot& robot, AbilityType type);
    bool restore_ability(Robot& robot, const AbilityState& state);
};

#endif
