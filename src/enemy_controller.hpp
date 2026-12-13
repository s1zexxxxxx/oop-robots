#ifndef ENEMY_CONTROLLER_HPP
#define ENEMY_CONTROLLER_HPP
#include "movement_system.hpp"
#include "ability_system.hpp"
#include "game_field.hpp"


class EnemyController{
    MovementSystem& movement_system_;
    RobotManager& robot_manager_;
    AbilitySystem& ability_system_;
    GameField& field_;
    
    bool try_use_ability(Robot& enemy, const Robot& player);
    Direction choose_direction(const Robot& enemy, const Robot& player) const;
    Direction choose_alternative_direction(const Robot& enemy, const Robot& player) const;
public:
    EnemyController(MovementSystem& movement_system, RobotManager& robot_manager, AbilitySystem& ability_system, GameField& field);
    void make_turn();
};


#endif
