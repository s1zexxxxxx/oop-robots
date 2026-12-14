#include "heal_ability.hpp"
#include "teleport_ability.hpp"
#include "rangedattack_ability.hpp"
#include "areaattack_ability.hpp"
#include "ability_system.hpp"
#include "ability.hpp"
#include "robot.hpp"
#include "robot_manager.hpp"
#include "game_field.hpp"


AbilitySystem::AbilitySystem(GameField& field, RobotManager& robot_manager) :
    field_(field), robot_manager_(robot_manager)
    { }

bool AbilitySystem::try_use(Robot& user, Ability& ability, Position target)
{
    if(!user.is_alive())
        return false;
    if(!user.get_statuses().allow_ability_use())
        return false;
    if(!ability.can_apply(user, target))
        return false;
    int energy_cost = ability.get_energy_cost();
    if(!user.spend_energy(energy_cost))
        return false;
    ability.apply(user, target);
    return true;
}

bool AbilitySystem::unlock(Robot& robot, AbilityType type)
{
    AbilitySet& abilities = robot.get_abilities();

    switch (type) {
        case AbilityType::Heal:
            return abilities.add(HealAbility{kInitialHealingAmount, kHealingEnergyCost});
        case AbilityType::Teleport:
            return abilities.add(TeleportAbility{kTeleportEnergyCost, field_, robot_manager_});
        case AbilityType::RangedAttack:
            return abilities.add(RangedAttackAbility{
                kRangedAttackEnergyCost, kRangedAttackDamage, field_, robot_manager_});
        case AbilityType::AreaAttack:
            return abilities.add(AreaAttackAbility{
                kAreaAttackEnergyCost, kAreaAttackDamage, robot_manager_});
        default:
            return false;
    }
}

bool AbilitySystem::restore_ability(Robot& robot, const AbilityState& s)
{
    auto& set = robot.get_abilities();
    switch (s.type) {
        case AbilityType::Heal:
            return set.add(HealAbility{s.power, s.energy_cost});
        case AbilityType::Teleport:
            return set.add(TeleportAbility{s.energy_cost, field_, robot_manager_});
        case AbilityType::RangedAttack:
            return set.add(RangedAttackAbility{
                s.energy_cost, s.power, field_, robot_manager_});
        case AbilityType::AreaAttack:
            return set.add(AreaAttackAbility{
                s.energy_cost, s.power, robot_manager_, s.radius});
    }
    return false;
}
