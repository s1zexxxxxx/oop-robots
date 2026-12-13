#ifndef SHIELD_STATUS_HPP
#define SHIELD_STATUS_HPP
#include "status.hpp"

class Robot;

class ShieldStatus : public Status{
    int amount_;
public:
    ShieldStatus(int amount);
    void apply(Robot& target) const override;
};

#endif
