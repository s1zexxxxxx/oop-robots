#include "position.hpp"
#include <cstdlib>


int Position::distance_to(const Position& other) const
{
    int abs_x = std::abs(x - other.x);
    int abs_y = std::abs(y - other.y);
    return abs_x > abs_y ? abs_x : abs_y;
}
