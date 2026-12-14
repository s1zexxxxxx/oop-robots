#ifndef ROBOT_HPP
#define ROBOT_HPP

#include "team.hpp"
#include "position.hpp"
#include "ability_set.hpp"
#include "status_set.hpp"
#include "robot_state.hpp"

class AbilitySystem;

class Robot {
    int health_; 
    int energy_;
    int experience_;
    int rank_;
    int experience_to_level_up_;
    Position position_;
    int movement_points_;


    int max_health_;
    int attack_;
    int max_energy_;
    int speed_;
    Team team_;
    
    AbilitySet abilities_;
    StatusSet statuses_;
    int pending_ability_choices_{0};
    
    
    static constexpr int kStartExperienceToLevelUp = 100;
    static constexpr int kExperienceThresholdGrowth = 50;
    static constexpr int kHealthBonusPerRank = 20;
    static constexpr int kAttackBonusPerRank = 5;
    static constexpr int kEnergyBonusPerRank = 10;
    static constexpr int kInteractionEnergyCost = 10;
    static constexpr int kHealAmount = 5;
    static constexpr int kExperienceForKill = 50;

    void level_up();

public:
    Robot(int max_health, int attack, int max_energy, int speed, Team team, int x, int y);
    explicit Robot(const RobotState& state);

    Team get_team() const;
    int get_max_health() const;
    int get_attack() const;
    int get_max_energy() const;
    int get_speed() const;
    int get_health() const;
    int get_energy() const;
    int get_experience() const;
    int get_rank() const;
    int get_experience_to_level_up() const;
    int get_x() const;
    int get_y() const;
    int get_movement_points() const;

    StatusSet& get_statuses();
    const StatusSet& get_statuses() const;
    int get_pending_ability_choices() const;

    bool apply_ability_choice(AbilityType type, AbilitySystem& system);
    void take_damage(int amount);
    void heal(int amount);
    bool is_alive() const;
    bool spend_energy(int amount);
    void restore_energy(int amount);
    void gain_experience(int amount);
    void deal_damage_to(Robot& other, int amount);
    bool interact_with(Robot& other);
    void move_to(int x, int y);
    void reset_movement_points();
    bool spend_movement_points(int amount);
    void end_movement();
    

    AbilitySet& get_abilities();
    const AbilitySet& get_abilities() const;

    void prepare_for_next_level(Position start);
    RobotState get_state() const;
};

#endif
