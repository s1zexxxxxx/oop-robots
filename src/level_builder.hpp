#ifndef LEVEL_BUILDER_HPP
#define LEVEL_BUILDER_HPP
#include "game_field.hpp"
#include "robot_manager.hpp"

class AbilitySystem;

class LevelBuilder{
    static constexpr int kPlayerMaxHealth = 100;
    static constexpr int kPlayerAttack = 20;
    static constexpr int kPlayerMaxEnergy = 50;
    static constexpr int kPlayerSpeed = 3;

    static constexpr int kEnemyMaxHealth = 60;
    static constexpr int kEnemyAttack = 10;
    static constexpr int kEnemyMaxEnergy = 30;
    static constexpr int kEnemySpeed = 2;

    static constexpr int kNoStatusThreshold = 70;
    static constexpr int kOneStatusThreshold = 95;

    static constexpr int kBurningTurns = 3;
    static constexpr int kShieldAmount = 20;

protected:
    void add_enemy(RobotManager& robot_manager, int x, int y, AbilitySystem& abilities, int rank = 1) const;
    void add_cell_statuses(GameField& field, const RobotManager& robot_manager, int no_status_threshold = kNoStatusThreshold) const;
public:
    void build(GameField& field, RobotManager& robot_manager, AbilitySystem& abilities, int level) const;
    bool has_next(int current_level) const;
    const char* mode_name() const;
    int level_limit() const;
};

#endif
