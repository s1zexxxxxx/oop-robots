#ifndef ABILITY_HPP
#define ABILITY_HPP

#include "position.hpp"

class Robot;
class GameField;
class RobotManager;

class Ability{

public:
    virtual int get_energy_cost() const = 0;
    virtual void upgrade() = 0;
    virtual bool can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const = 0;
    virtual void apply(Robot& user, GameField& field, RobotManager& robots, Position target) = 0;

    virtual ~Ability() = 0;

};



#endif
