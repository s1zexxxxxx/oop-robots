#include "slow_status.hpp"
#include "overload_status.hpp"
#include "burning_status.hpp"
#include "shield_status.hpp"
#include <stdexcept>
#include <iostream>


template<class LevelStrategy> Game<LevelStrategy>::Game() : field_(kFieldWidth, kFieldHeight), ability_system_(field_, robot_manager_), movement_system_(field_, robot_manager_),
                enemy_controller_(movement_system_, robot_manager_, ability_system_, field_)
{
    robot_manager_.add_robot(Robot(
    kPlayerMaxHealth, kPlayerAttack, kPlayerMaxEnergy, kPlayerSpeed,
    Team::Player, 1, 1));
    level_builder_.build(field_, robot_manager_, ability_system_, current_level_);
}

template<class LevelStrategy> Game<LevelStrategy>::Game(const GameState& s)
    : field_(s.width, s.height),
      ability_system_(field_, robot_manager_),
      movement_system_(field_, robot_manager_),
      enemy_controller_(movement_system_, robot_manager_, ability_system_, field_)
{
    current_level_ = s.level;

    for (int y = 0; y < s.height; ++y) {
        for (int x = 0; x < s.width; ++x) {
            const CellState& saved = s.cells[y * s.width + x];
            field_.set_cell_type(x, y, saved.type);
            auto& statuses = field_.get_cell(x, y).get_statuses();
            for (const StatusState& status : saved.statuses)
                restore_status(statuses, status);
        }
    }

    for (const RobotState& saved : s.robots) {
        Robot robot(saved);
        for (const StatusState& status : saved.statuses)
            restore_status(robot.get_statuses(), status);
        for (const AbilityState& ability : saved.abilities) {
            if (!ability_system_.restore_ability(robot, ability))
                throw std::invalid_argument("Unable to restore ability");
        }
        robot_manager_.add_robot(robot);
    }
}


template<class LevelStrategy> void Game<LevelStrategy>::end_round()
{
    for(Robot& robot : robot_manager_.get_robots()){
        if(robot.is_alive())
            robot.restore_energy(kEnergyRestorePerRound);
    }
    robot_manager_.remove_dead();
}

template<class LevelStrategy> void Game<LevelStrategy>::start_next_level()
{
    robot_manager_.remove_dead();
    field_ = GameField(kFieldWidth, kFieldHeight);

    Robot* player = robot_manager_.get_player();
    player->prepare_for_next_level(Position{1, 1});

    ++current_level_;
    level_builder_.build(field_, robot_manager_, ability_system_, current_level_);
}

template<class LevelStrategy> template<class Set> void Game<LevelStrategy>::restore_status(Set& set, const StatusState& s)
{
    switch (s.type) {
        case StatusType::Slow:     set.add(SlowStatus{s.value}); break;
        case StatusType::Overload: set.add(OverloadStatus{}); break;
        case StatusType::Burning:  set.add(BurningStatus{s.value}); break;
        case StatusType::Shield:   set.add(ShieldStatus{s.value}); break;
    }
}


template<class LevelStrategy> TurnResult Game<LevelStrategy>::finish_player_turn()
{
    Robot* robot = robot_manager_.get_player();
    robot->get_statuses().on_turn_end(*robot);

    if (robot->is_alive() && robot_manager_.count_enemies() > 0)
        enemy_controller_.make_turn();

    if (!robot->is_alive())
        return TurnResult::Defeat;

    if (robot_manager_.count_enemies() == 0) {
        if (!level_builder_.has_next(current_level_))
            return TurnResult::Victory;

        start_next_level();
        return TurnResult::NextLevel;
    }

    end_round();
    robot_manager_.get_player()->reset_movement_points();
    return TurnResult::Continue;
}

template<class LevelStrategy> GameState Game<LevelStrategy>::get_state() const
{
    GameState state;
    state.mode = level_builder_.mode_name();
    state.level_limit = level_builder_.level_limit();
    state.level = current_level_;
    state.width = field_.get_width();
    state.height = field_.get_height();

    for (int y = 0; y < state.height; ++y) {
        for (int x = 0; x < state.width; ++x) {
            const Cell& cell = field_.get_cell(x, y);
            state.cells.push_back({cell.get_type(), cell.get_statuses().get_state()});
        }
    }

    for (const Robot& robot : robot_manager_.get_robots())
        state.robots.push_back(robot.get_state());

    return state;
}
