#include <cstdlib>
#include "enemy_controller.hpp"


EnemyController::EnemyController(MovementSystem& movement_system, RobotManager& robot_manager, AbilitySystem& ability_system, GameField& field)
    : movement_system_(movement_system), robot_manager_(robot_manager), ability_system_(ability_system), field_(field)
{ }

bool EnemyController::try_use_ability(Robot& enemy, const Robot& player)
{
    Ability* ability_heal_enemy = enemy.get_abilities().get(AbilityType::Heal);
    if(ability_heal_enemy){
        Position target {enemy.get_x(), enemy.get_y()};
        return ability_system_.try_use(enemy, *ability_heal_enemy, target);
    }

    Ability* ability_teleport_enemy = enemy.get_abilities().get(AbilityType::Teleport);
    if(!ability_teleport_enemy)
        return false;
    Position player_position {player.get_x(), player.get_y()};
    Position best_target {enemy.get_x(), enemy.get_y()};
    int best_distance = best_target.distance_to(player_position);
    bool found = false;

    for(int row = 0; row < field_.get_height(); row++){
       for(int column = 0; column < field_.get_width(); column++){
            Position candidate {column, row};
            if(!ability_teleport_enemy->can_apply(enemy, field_, robot_manager_, candidate))
                continue;
            int distance = candidate.distance_to(player_position);
            if(distance < best_distance){
                best_target = candidate;
                best_distance = distance;
                found = true;
            }
        }
    }
    if(!found)
        return false;
    else
        return ability_system_.try_use(enemy, *ability_teleport_enemy, best_target);
    
}

Direction EnemyController::choose_direction(const Robot& enemy, const Robot& player) const
{
    int dx = player.get_x() - enemy.get_x();
    int dy = player.get_y() - enemy.get_y();

    if(std::abs(dx) >= std::abs(dy)){
        if(dx > 0)
            return Direction::Right;
        return Direction::Left;
    }
    if(dy > 0)
        return Direction::Down;
    return Direction::Up;
}

Direction EnemyController::choose_alternative_direction(const Robot& enemy, const Robot& player) const
{
    int dx = player.get_x() - enemy.get_x();
    int dy = player.get_y() - enemy.get_y();

    if(std::abs(dx) >= std::abs(dy)){
        if(dy >= 0)
            return Direction::Down;
        return Direction::Up;
    }
    if(dx >= 0)
        return Direction::Right;
    return Direction::Left;

}

void EnemyController::make_turn()
{
    Robot* robot_player = robot_manager_.get_player();
    if(robot_player == nullptr)
        return;
    for(Robot& robot : robot_manager_.get_robots()){
        if(!robot_player->is_alive())
            return;
        if(robot.get_team() != Team::Enemy || !robot.is_alive())
            continue;
        
        robot.reset_movement_points();

        while(try_use_ability(robot, *robot_player)){ }

        while(robot.get_movement_points() > 0 && robot_player->is_alive()){
            Direction direction = choose_direction(robot, *robot_player);
            Direction alternarive_direction = choose_alternative_direction(robot, *robot_player);
            if(!movement_system_.try_move(robot, direction)){
                if(!movement_system_.try_move(robot, alternarive_direction))
                    break;
            }
        }

        robot.get_statuses().on_turn_end(robot);
    }
}
