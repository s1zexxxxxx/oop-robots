#ifndef FIELD_RENDERER_HPP
#define FIELD_RENDERER_HPP
#include <string>
#include <array>
#include "robot_manager.hpp"
#include "game_field.hpp"

class FieldRenderer{
protected:
    std::array<int, 5> colors_{};
    std::string symbols_ = ".~#EP";
    char cell_symbol(const Cell& cell) const;
    char robot_symbol(const Robot& robot) const;
public:
    explicit FieldRenderer(const std::string& = "") {}
    void render(const GameField& field, const RobotManager& robot_manager) const;
    void render_status(const Robot& robot) const;
    void render_message(const std::string& message) const;
    void render_enemies_status(const RobotManager& robot_manager) const;
};


class ConfigurableRenderer : public FieldRenderer {
public:
    explicit ConfigurableRenderer(const std::string& mode);
};

#endif
