#include <iostream>
#include <fstream>
#include <set>
#include "field_renderer.hpp"


#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

ConfigurableRenderer::ConfigurableRenderer(const std::string& mode)
{
    std::ifstream input("symbols.txt");
    std::string name;
    while (input >> name) {
        std::string symbols;
        std::array<int, 5> colors{};
        if (!(input >> symbols) || symbols.size() != colors.size() ||
            std::set<char>(symbols.begin(), symbols.end()).size() != symbols.size())
            return;

        for (int& color : colors) {
            if (!(input >> color) || color < 30 || color > 37)
                return;
        }
        if (name != mode)
            continue;

        symbols_ = symbols;
#ifdef _WIN32
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD flags = 0;
        if (GetConsoleMode(output, &flags) && !SetConsoleMode(output, flags | 0x0004))
            return;
#endif
        colors_ = colors;
        return;
    }
}
char FieldRenderer::cell_symbol(const Cell& cell) const
{
    if(cell.get_type() == CellType::Normal)
        return symbols_[0];
    else if(cell.get_type() == CellType::Rough)
        return symbols_[1];
    else 
        return symbols_[2];
}

char FieldRenderer::robot_symbol(const Robot& robot) const
{
    if(robot.get_team() == Team::Enemy)
        return symbols_[3];
    else 
        return symbols_[4];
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
            const char symbol = picture[y][x];
            const int color = colors_[symbols_.find(symbol)];
            if (color)
                std::cout << "\033[" << color << 'm' << symbol << "\033[0m ";
            else
                std::cout << symbol << ' ';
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


