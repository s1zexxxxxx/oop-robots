#include <random>
#include <cstddef>
#include "level_builder.hpp"

void LevelBuilder::add_enemy(RobotManager& robot_manager, int x, int y) const
{
    Robot enemy(kEnemyMaxHealth, kEnemyAttack, kEnemyMaxEnergy, kEnemySpeed, Team::Enemy, x, y);
    std::random_device generator;
    std::uniform_int_distribution<int> choice(0,1);
    int value = choice(generator);
    if(value == 0)
        enemy.get_abilities().unlock(AbilityType::Heal);
    else 
        enemy.get_abilities().unlock(AbilityType::Teleport);
    robot_manager.add_robot(enemy);
}

void LevelBuilder::add_cell_statuses(GameField& field, const RobotManager& robot_manager) const
{
    std::random_device generator;
    std::uniform_int_distribution<int> count_choice(0, 99);
    std::uniform_int_distribution<int> type_choice(0, 3);

    for(int row = 0; row < field.get_height(); ++row){
        for(int column = 0; column < field.get_width(); ++column){
            Cell& cell = field.get_cell(column, row);
            if(!cell.is_passable())
                continue;
            if(robot_manager.find_robot_at(column, row))
                continue;
            int value = count_choice(generator);
            std::size_t desired_count = 0;
            if(value < kNoStatusThreshold)
                desired_count = 0;
            else if(value < kOneStatusThreshold)
                desired_count = 1;
            else 
                desired_count = 2;
            
            while(cell.get_statuses().size() < desired_count){
                int status_value = type_choice(generator);
                StatusType type = static_cast<StatusType>(status_value);
                cell.get_statuses().add(type);
            }
        }
    }
}

void LevelBuilder::build(GameField& field, RobotManager& robot_manager) const
{
    robot_manager.add_robot(Robot(kPlayerMaxHealth, kPlayerAttack, kPlayerMaxEnergy, kPlayerSpeed, Team::Player, 1, 1));
    add_enemy(robot_manager, 8, 1);
    add_enemy(robot_manager, 1, 8);
    add_enemy(robot_manager, 8, 8);

    field.set_cell_type(5, 1, CellType::Blocked);
    field.set_cell_type(2, 5, CellType::Blocked);
    field.set_cell_type(7, 8, CellType::Blocked);
    field.set_cell_type(1, 2, CellType::Blocked);
    field.set_cell_type(7, 4, CellType::Blocked);

    field.set_cell_type(2, 1, CellType::Rough);
    field.set_cell_type(5, 4, CellType::Rough);
    field.set_cell_type(4, 7, CellType::Rough);

    add_cell_statuses(field, robot_manager);
}
