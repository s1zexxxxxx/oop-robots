#include <stdexcept>
#include "areaattack_ability.hpp"
#include "robot.hpp"
#include "robot_manager.hpp"


AreaAttackAbility::AreaAttackAbility(int energy_cost, int damage) : energy_cost_(energy_cost), damage_(damage), radius_(kInitialRadius)
{ 
    if(energy_cost_ <= 0)
        throw std::invalid_argument("energy_cost must be positive");
    if(damage <= 0)
        throw std::invalid_argument("damage must be positive");
}

bool AreaAttackAbility::is_target(const Robot& user, const Robot& candidate) const
{
    if(!candidate.is_alive())
        return false;
    if(&candidate == &user)
        return false;
    Position current_user{user.get_x(), user.get_y()};
    Position current_candidate{candidate.get_x(), candidate.get_y()};
    int distance = current_user.distance_to(current_candidate);
    if(distance > radius_)
        return false;
    return true;
}

int AreaAttackAbility::get_energy_cost() const
{
    return energy_cost_;
}

void AreaAttackAbility::upgrade()
{
   radius_ += kRadiusBonusPerUpgrade;
}

bool AreaAttackAbility::can_apply(const Robot& user, const GameField&, const RobotManager& robots, Position) const
{
    if(!user.is_alive())
        return false;
    for(const Robot& candidate : robots.get_robots()){
        if(is_target(user, candidate))
            return true;
    }
    return false;
}

void AreaAttackAbility::apply(Robot& user, GameField&, RobotManager& robots, Position)
{
    for(Robot& candidate : robots.get_robots()){
        if(is_target(user, candidate))
            user.deal_damage_to(candidate, damage_);
    }
}
