#ifndef SAVE_SYSTEM_HPP
#define SAVE_SYSTEM_HPP

#include <string>
#include <istream>
#include "game_state.hpp"

class SaveSystem {
    bool read_statuses(std::istream& in, std::vector<StatusState>& result, int count, bool for_cell) const;
    bool read_cells(std::istream& in, GameState& state) const;
    bool read_robot(std::istream& in, RobotState& robot) const;
public:
    bool save(const GameState& state, const std::string& filename) const;
    bool load(GameState& result, const std::string& filename) const;
};

#endif
