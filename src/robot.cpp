#include <stdexcept>
#include "robot.hpp"

Robot::Robot(int max_health, int attack, int max_energy, int speed, Team team, int x, int y)
        : health_(max_health), energy_(max_energy), experience_(0), rank_(1), experience_to_level_up_(kStartExperienceToLevelUp),
          position_{x,y}, movement_points_(speed), max_health_(max_health), attack_(attack), max_energy_(max_energy), speed_(speed),
          team_(team)
{
    if(max_health_ <= 0)
        throw std::invalid_argument("max_health must be positive");
    if(attack_ <= 0)
        throw std::invalid_argument("attack must be positive");
    if(max_energy_ <= 0)
        throw std::invalid_argument("max_energy must be positive");
    if(speed_ <= 0)
        throw std::invalid_argument("speed must be positive");
}

int Robot::get_attack() const
{
    return attack_;
}

int Robot::get_energy() const
{
    return energy_;
}

int Robot::get_experience() const
{
    return experience_;
}

int Robot::get_experience_to_level_up() const
{
    return experience_to_level_up_;
}

int Robot::get_health() const
{
    return health_;
}

int Robot::get_max_energy() const
{
    return max_energy_;
}

int Robot::get_max_health() const
{
    return max_health_;
}

int Robot::get_rank() const
{
    return rank_;
}

int Robot::get_speed() const
{
    return speed_;
}

Team Robot::get_team() const
{
    return team_;
}

int Robot::get_x() const
{
    return position_.x;
}

int Robot::get_y() const
{
    return position_.y;
}

int Robot::get_movement_points() const
{
    return movement_points_;
}

int Robot::get_pending_ability_choices() const
{
    return pending_ability_choices_;
}

StatusSet& Robot::get_statuses()
{
    return statuses_;
}

const StatusSet& Robot::get_statuses() const
{
    return statuses_;
}

bool Robot::apply_ability_choice(AbilityType type)
{
    if(!pending_ability_choices_)
        return false;
    Ability* ability = abilities_.get(type);
    if(!ability){
        if(!abilities_.unlock(type))
            return false;
    } else
        ability->upgrade();
    
    pending_ability_choices_ -= 1;
    return true;
}

void Robot::take_damage(int amount)
{
    if(amount < 0)
        amount = 0;
    amount = statuses_.absorb_damage(amount);
    health_ -= amount;
    if(health_ < 0)
        health_ = 0;
}

void Robot::heal(int amount)
{
    if(amount < 0)
        amount = 0;
    health_ += amount;
    if(health_ > max_health_)
        health_ = max_health_;
}

bool Robot::is_alive() const
{
    return health_ > 0;
}

bool Robot::spend_energy(int amount)
{
    if(amount < 0)
        amount = 0;
    if(energy_ >= amount){
        energy_ -= amount;
        return true;
    }
    return false;
}

void Robot::restore_energy(int amount)
{
    if(amount < 0)
        amount = 0;
    energy_ += amount;
    if(energy_ > max_energy_)
        energy_ = max_energy_;
}

void Robot::level_up()
{
    experience_ -= experience_to_level_up_;
    experience_to_level_up_ += kExperienceThresholdGrowth;
    rank_ += 1;
    max_energy_ += kEnergyBonusPerRank;
    max_health_ += kHealthBonusPerRank;
    attack_ += kAttackBonusPerRank;
    health_ = max_health_;
    if(team_ == Team::Player)
        pending_ability_choices_+= 1;
}

void Robot::gain_experience(int amount)
{
    if(amount < 0)
        amount = 0;
    experience_ += amount;
    while(experience_ >= experience_to_level_up_)
        level_up();
}

void Robot::deal_damage_to(Robot& other, int amount)
{
    if(!is_alive() || !other.is_alive() || amount <= 0)
        return;
    other.take_damage(amount);
    if(!other.is_alive())
        gain_experience(kExperienceForKill);
}

bool Robot::interact_with(Robot& other)
{
    if(!other.is_alive())
        return false;
    if(!spend_energy(kInteractionEnergyCost))
        return false;
    if(other.get_team() == get_team())
        other.heal(kHealAmount);
    else 
        deal_damage_to(other, attack_);
    return true;
}

void Robot::move_to(int x, int y)
{
    position_.x = x; 
    position_.y = y;
}

void Robot::reset_movement_points()
{
    movement_points_ = speed_;
}

bool Robot::spend_movement_points(int amount)
{
    if(amount < 0)
        amount = 0;
    if(movement_points_ >= amount){
        movement_points_ -= amount;
        return true;
    }
    return false;
}

void Robot::end_movement()
{
    movement_points_ = 0;
}

AbilitySet& Robot::get_abilities()
{
    return abilities_;
}

const AbilitySet& Robot::get_abilities() const
{
    return abilities_;
}
