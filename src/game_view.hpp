#ifndef GAME_VIEW_HPP
#define GAME_VIEW_HPP

#include "field_renderer.hpp"

template<class Renderer>
class GameView {
    Renderer renderer_;

public:
    explicit GameView(const std::string& mode) : renderer_(mode) {}

    void show_turn(const GameField& field, const RobotManager& robots, const Robot& player) const
    {
        renderer_.render(field, robots);
        renderer_.render_status(player);
        renderer_.render_enemies_status(robots);
    }

    void show_message(const std::string& message) const
    {
        renderer_.render_message(message);
    }
};

#endif
