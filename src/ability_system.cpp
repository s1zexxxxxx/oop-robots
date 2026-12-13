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
    if(!ability.can_apply(user, field_, robot_manager_, target))
        return false;
    int energy_cost = ability.get_energy_cost();
    if(!user.spend_energy(energy_cost))
        return false;
    ability.apply(user, field_, robot_manager_, target);
    return true;
}
