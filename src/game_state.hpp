#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

#include <string>
#include <vector>
#include "cell_state.hpp"
#include "robot_state.hpp"

struct GameState {
    std::string mode;
    int level_limit{};
    int level{};
    int width{};
    int height{};
    std::vector<CellState> cells;
    std::vector<RobotState> robots;
};

#endif
