#ifndef STATUS_HPP
#define STATUS_HPP

#include "status_state.hpp"
class Robot;

class Status{
public:
    virtual void apply(Robot& target) const = 0;
    virtual ~Status() = 0;
    virtual Status* clone() const = 0;
    virtual StatusState get_state() const = 0;

    virtual int absorb_damage(int damage) 
    { 
        return damage; 
    }

    virtual bool is_expired() const
    {
        return false;
    }
    virtual bool merge_with(const Status&) 
    { 
        return false; 
    }
    virtual bool can_move() const 
    { 
        return true; 
    }
    virtual bool allow_ability_use() 
    { 
        return true; 
    }
    virtual int on_turn_end()
    { 
        return 0; 
    }
};


#endif
