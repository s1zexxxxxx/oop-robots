#ifndef ABILITY_STATE_HPP
#define ABILITY_STATE_HPP

#include "ability_type.hpp"

struct AbilityState {
    AbilityType type{};
    int energy_cost{};
    int power{};
    int radius{};
};

#endif
