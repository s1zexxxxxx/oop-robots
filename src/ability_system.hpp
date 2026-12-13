#ifndef ABILITY_SYSTEM_HPP
#define ABILITY_SYSTEM_HPP

#include "position.hpp"

class GameField;
class Robot;
class RobotManager;
class Ability;

class AbilitySystem{
    GameField& field_;
    RobotManager& robot_manager_;
public:
    AbilitySystem(GameField& field, RobotManager& robot_manager);
    bool try_use(Robot& user, Ability& ability, Position target);
};

#endif
