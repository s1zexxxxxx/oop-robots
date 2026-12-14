#ifndef ROBOT_STATE_HPP
#define ROBOT_STATE_HPP

#include <vector>
#include "ability_state.hpp"
#include "status_state.hpp"
#include "position.hpp"
#include "team.hpp"

struct RobotState {
    Position position{};
    Team team{};
    int health{};
    int max_health{};
    int energy{};
    int max_energy{};
    int attack{};
    int speed{};
    int movement_points{};
    int experience{};
    int experience_to_level_up{};
    int rank{};
    int pending_ability_choices{};

    std::vector<AbilityState> abilities;
    std::vector<StatusState> statuses;
};

#endif
