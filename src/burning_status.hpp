#ifndef BURNING_STATUS_HPP
#define BURNING_STATUS_HPP
#include "status.hpp"

class Robot;

class BurningStatus : public Status{
    int turns_;
public:
    BurningStatus(int turns);
    void apply(Robot& target) const override;
};

#endif
