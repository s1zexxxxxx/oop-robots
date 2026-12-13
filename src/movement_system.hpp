#ifndef MOVEMENT_SYSTEM_HPP
#define MOVEMENT_SYSTEM_HPP
#include <string>
#include "game_field.hpp"
#include "robot_manager.hpp"
#include "direction.hpp"

class MovementSystem{
    GameField& field_;
    RobotManager& robot_manager_;
public:
    MovementSystem(GameField& field, RobotManager& robot_manager);

    bool try_move(Robot& robot, Direction direction);
};



#endif
