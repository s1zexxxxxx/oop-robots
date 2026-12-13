#ifndef CELL_HPP
#define CELL_HPP

#include "cell_type.hpp"
#include "cell_status_set.hpp"

class Cell{
    CellType type_;
    CellStatusSet statuses_;

    static constexpr int kNormalMovementCost = 1;
    static constexpr int kRoughMovementCost = 2;
public:
    Cell(CellType type);
    
    CellType get_type() const;
    bool is_passable() const;
    int get_movement_cost() const;
    CellStatusSet& get_statuses();
    const CellStatusSet& get_statuses() const;
};

#endif
