#include <stdexcept>
#include "cell.hpp"


Cell::Cell(CellType type) : type_(type)
{ }

CellType Cell::get_type() const
{
    return type_;
}

bool Cell::is_passable() const
{
    if(type_ == CellType::Blocked)
        return false;
    return true;
}

int Cell::get_movement_cost() const
{
    if(!is_passable())
        throw std::logic_error("cannot get movement cost of a blocked cell");
    if(type_ == CellType::Normal)
        return kNormalMovementCost;
    return kRoughMovementCost;
}

CellStatusSet& Cell::get_statuses()
{
    return statuses_;
}

const CellStatusSet& Cell::get_statuses() const
{
    return statuses_;
}
