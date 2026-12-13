#include <stdexcept>
#include "rangedattack_ability.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "robot_manager.hpp"


RangedAttackAbility::RangedAttackAbility(int energy_cost, int damage) : energy_cost_(energy_cost), damage_(damage)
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

bool RangedAttackAbility::can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const
{
    if(!user.is_alive())
        return false;
    if(!field.is_inside(target.x, target.y))
        return false;
    const Robot* target_robot = robots.find_robot_at(target.x, target.y);
    if(!target_robot || target_robot == &user)
        return false;
    Position current{user.get_x(), user.get_y()};
    int distance = current.distance_to(target);
    if(distance > kAttackRadius)
        return false;
    return true;
}

void RangedAttackAbility::apply(Robot& user, GameField&, RobotManager& robots, Position target)
{
    Robot* target_robot = robots.find_robot_at(target.x, target.y);
    user.deal_damage_to(*target_robot, damage_);
}
