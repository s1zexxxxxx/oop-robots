#ifndef GAME_HPP
#define GAME_HPP

#include <optional>
#include "movement_system.hpp"
#include "enemy_controller.hpp"
#include "field_renderer.hpp"
#include "console_input.hpp"
#include "level_builder.hpp"
#include "ability_system.hpp"
#include "game_state.hpp"
#include "save_system.hpp"
#include "game_view.hpp"
#include "turn_result.hpp"

template<class LevelStrategy>

class Game{
    GameField field_;
    RobotManager robot_manager_;
    AbilitySystem ability_system_;
    MovementSystem movement_system_;
    EnemyController enemy_controller_;
    LevelStrategy level_builder_;

    static constexpr int kFieldWidth = 10;
    static constexpr int kFieldHeight = 10;
    static constexpr int kEnergyRestorePerRound = 5;

    static constexpr int kPlayerMaxHealth = 100;
    static constexpr int kPlayerAttack = 20;
    static constexpr int kPlayerMaxEnergy = 50;
    static constexpr int kPlayerSpeed = 3;

    void end_round();

    int current_level_ = 1;
    void start_next_level();
    template<class Set> void restore_status(Set& set, const StatusState& state);

public:
    std::string mode_name() const { return level_builder_.mode_name(); }
    explicit Game(const GameState& state);
    Game();

    const GameField& get_field() const
    {
        return field_;
    }

    const RobotManager& get_robots() const
    {
        return robot_manager_;
    }

    const Robot& player() const
    {
        return *robot_manager_.get_player();
    }

    bool choose_initial(AbilityType type)
    {
        return ability_system_.unlock(*robot_manager_.get_player(), type);
    }

    bool choose_reward(AbilityType type)
    {
        return robot_manager_.get_player()->apply_ability_choice(type, ability_system_);
    }

    bool move_player(Direction direction)
    {
        return movement_system_.try_move(*robot_manager_.get_player(), direction);
    }

    bool has_ability(AbilityType type)
    {
        return robot_manager_.get_player()->get_abilities().get(type) != nullptr;
    }

    bool use_ability(AbilityType type, Position target)
    {
        Robot& robot = *robot_manager_.get_player();
        Ability* ability = robot.get_abilities().get(type);
        return ability && ability_system_.try_use(robot, *ability, target);
    }

    TurnResult finish_player_turn();
    GameState get_state() const;
};

#include "game.tpp"

#endif
