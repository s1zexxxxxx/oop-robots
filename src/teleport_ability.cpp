#include <stdexcept>
#include "teleport_ability.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "robot_manager.hpp"


TeleportAbility::TeleportAbility(int energy_cost) : energy_cost_(energy_cost)
{ 
    if(energy_cost_ <= 0)
        throw std::invalid_argument("energy_cost must be positive");
}

int TeleportAbility::get_energy_cost() const
{
    return energy_cost_;
}

void TeleportAbility::upgrade()
{
    energy_cost_ -= kEnergyCostReductionPerUpgrade;
    if(energy_cost_ < kMinEnergyCost)
        energy_cost_ = kMinEnergyCost;
}

bool TeleportAbility::can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const
{
    if(!user.get_statuses().can_move())
        return false;
    if(!user.is_alive() || !field.is_inside(target.x, target.y))
        return false;
    const Cell& cell = field.get_cell(target.x, target.y);

    if(!cell.is_passable())
        return false;
    if(robots.find_robot_at(target.x, target.y) != nullptr)
        return false;

    Position current{user.get_x(), user.get_y()};
    int distance = current.distance_to(target);
    if(distance > kTeleportRadius)
        return false;
    return true;
}

void TeleportAbility::apply(Robot& user, GameField& field, RobotManager&, Position target)
{
    user.move_to(target.x, target.y);
    field.on_robot_enter(user);
}
