#ifndef SHIELD_STATUS_HPP
#define SHIELD_STATUS_HPP
#include "status.hpp"

class Robot;

class ShieldStatus : public Status{
    int amount_;
public:
    ShieldStatus(int amount);
    void apply(Robot& target) const override;
    Status* clone() const override;
    int absorb_damage(int damage) override;
    bool is_expired() const override;
    StatusState get_state() const override;
};

#endif
