#include <stdexcept>
#include "rangedattack_ability.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "robot_manager.hpp"


RangedAttackAbility::RangedAttackAbility(int energy_cost, int damage, const GameField& field, RobotManager& robots) : energy_cost_(energy_cost), damage_(damage), field_(field), robots_(robots)
{ 
    if(energy_cost_ <= 0)
        throw std::invalid_argument("energy_cost must be positive");
    if(damage <= 0)
        throw std::invalid_argument("damage must be positive");
}

int RangedAttackAbility::get_energy_cost() const
{
    return energy_cost_;
}

void RangedAttackAbility::upgrade()
{
    damage_ += kDamageBonusPerUpgrade;
}

bool RangedAttackAbility::can_apply(const Robot& user, Position target) const
{
    if(!user.is_alive())
        return false;
    if(!field_.is_inside(target.x, target.y))
        return false;
    const Robot* target_robot = robots_.find_robot_at(target.x, target.y);
    if(!target_robot || target_robot == &user)
        return false;
    Position current{user.get_x(), user.get_y()};
    int distance = current.distance_to(target);
    if(distance > kAttackRadius)
        return false;
    return true;
}

void RangedAttackAbility::apply(Robot& user, Position target)
{
    Robot* target_robot = robots_.find_robot_at(target.x, target.y);
    user.deal_damage_to(*target_robot, damage_);
}

AbilityType RangedAttackAbility::get_type() const
{
    return AbilityType::RangedAttack;
}

Ability* RangedAttackAbility::clone() const
{
    return new RangedAttackAbility(*this);
}

AbilityState RangedAttackAbility::get_state() const
{
    return {get_type(), energy_cost_, damage_, kAttackRadius};
}
