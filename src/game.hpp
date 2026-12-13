#ifndef GAME_HPP
#define GAME_HPP
#include "movement_system.hpp"
#include "enemy_controller.hpp"
#include "field_renderer.hpp"
#include "console_input.hpp"
#include "level_builder.hpp"
#include "ability_system.hpp"


class Game{
    GameField field_;
    RobotManager robot_manager_;
    AbilitySystem ability_system_;
    MovementSystem movement_system_;
    EnemyController enemy_controller_;
    FieldRenderer renderer_;
    ConsoleInput input_;
    LevelBuilder level_builder_;
    bool quit_requested_;

    static constexpr int kFieldWidth = 10;
    static constexpr int kFieldHeight = 10;
    static constexpr int kEnergyRestorePerRound = 5;

    bool check_game_over();
    bool resolve_ability_choices();
    void use_player_ability(AbilityType type);
    void play_player_turn();
    void end_round();
    Direction to_direction(Command command) const;
    bool to_ability_type(Command command, AbilityType& type) const;
    bool choose_initial_ability();
public:
    Game();
    void run();
};

#endif
