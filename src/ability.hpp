#ifndef ABILITY_HPP
#define ABILITY_HPP

#include "position.hpp"
#include "ability_type.hpp"
#include "ability_state.hpp"

class Robot;
class GameField;
class RobotManager;

class Ability{

public:
    virtual int get_energy_cost() const = 0;
    virtual void upgrade() = 0;
    virtual bool can_apply(const Robot& user, Position target) const = 0;
    virtual void apply(Robot& user, Position target) = 0;
    virtual AbilityType get_type() const = 0;
    virtual Ability* clone() const = 0;
    virtual AbilityState get_state() const = 0;

    virtual ~Ability() = 0;

};



#endif
