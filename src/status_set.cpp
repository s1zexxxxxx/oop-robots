#include "status_set.hpp"
#include "robot.hpp"


void StatusSet::add_slow()
{
    slow_turns_ += 1;
}

void StatusSet::add_overload()
{
    overloaded_ = true;
}

void StatusSet::add_burning(int turns)
{
    if(turns > 0)
        burning_turns_ += turns;
}

void StatusSet::add_shield(int amount)
{
    if(amount > 0)
        shield_ += amount;
}

bool StatusSet::can_move() const
{
    return slow_turns_ == 0;
}


bool StatusSet::allow_ability_use()
{
    if(overloaded_){
        overloaded_ = false;
        return false;
    } else 
        return true;
}

int StatusSet::absorb_damage(int amount)
{
    if(amount <= 0)
        return 0;
    int absorbed_damage = shield_ > amount ? amount : shield_;
    shield_ -= absorbed_damage;
    return amount - absorbed_damage;
}

void StatusSet::on_turn_end(Robot& robot)
{
    if(slow_turns_ > 0)
        slow_turns_ -= 1;
    if(burning_turns_ > 0){
        robot.take_damage(kBurnDamagePerTurn);
        burning_turns_ -= 1;
    }
}
