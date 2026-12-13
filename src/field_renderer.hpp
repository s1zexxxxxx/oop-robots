#ifndef FIELD_RENDERER_HPP
#define FIELD_RENDERER_HPP
#include <string>
#include "robot_manager.hpp"
#include "game_field.hpp"

class FieldRenderer{
    char cell_symbol(const Cell& cell) const;
    char robot_symbol(const Robot& robot) const;
public:
    void render(const GameField& field, const RobotManager& robot_manager) const;
    void render_status(const Robot& robot) const;
    void render_message(const std::string& message) const;
    void render_enemies_status(const RobotManager& robot_manager) const;
};


#endif
