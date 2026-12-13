#include <iostream>
#include "field_renderer.hpp"


char FieldRenderer::cell_symbol(const Cell& cell) const
{
    if(cell.get_type() == CellType::Normal)
        return '.';
    else if(cell.get_type() == CellType::Rough)
        return '~';
    else 
        return '#';
}

char FieldRenderer::robot_symbol(const Robot& robot) const
{
    if(robot.get_team() == Team::Enemy)
        return 'E';
    else 
        return 'P';
}

void FieldRenderer::render(const GameField& field, const RobotManager& robot_manager) const
{
    int height = field.get_height();
    int width = field.get_width();

    std::vector<std::string> picture(height, std::string(width, ' '));

    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            picture[y][x] = cell_symbol(field.get_cell(x, y));
        }
    }

    for(const Robot& robot : robot_manager.get_robots()){
        if(robot.is_alive()){
            int x = robot.get_x();
            int y = robot.get_y();
            picture[y][x] = robot_symbol(robot);
        }
    }

    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
           std::cout << picture[y][x] << ' ';
        }
        std::cout << std::endl;
    }
}

void FieldRenderer::render_status(const Robot& robot) const
{
    std::cout << "Player: " << "HP " << robot.get_health() << "/" << robot.get_max_health() 
              << " | EN " << robot.get_energy() << "/" << robot.get_max_energy()
              << " | ATK " << robot.get_attack() << " | RANK " << robot.get_rank()
              << " | EXP " << robot.get_experience() << "/" << robot.get_experience_to_level_up()
              << " | MOVE " << robot.get_movement_points() << std::endl;
}

void FieldRenderer::render_enemies_status(const RobotManager& robot_manager) const
{
    for(const Robot& robot : robot_manager.get_robots()){
        if(!robot.is_alive() || robot.get_team() != Team::Enemy)
            continue;
        std::cout << "Enemy " << "(" << robot.get_x() << "," << robot.get_y() << "): HP " 
                  << robot.get_health() << "/" << robot.get_max_health() << " | EN " 
                  << robot.get_energy() << "/" << robot.get_max_energy() << std::endl;
    }
}

void FieldRenderer::render_message(const std::string& message) const
{
    std::cout << message << std::endl;
}


