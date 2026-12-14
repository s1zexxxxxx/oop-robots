#ifndef CELL_STATE_HPP
#define CELL_STATE_HPP

#include <vector>
#include "cell_type.hpp"
#include "status_state.hpp"

struct CellState {
    CellType type{};
    std::vector<StatusState> statuses;
};

#endif
