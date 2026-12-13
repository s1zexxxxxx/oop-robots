#ifndef SLOW_STATUS_HPP
#define SLOW_STATUS_HPP
#include "status.hpp"

class Robot;

class SlowStatus : public Status{
public:
    void apply(Robot& target) const override;
};

#endif
