#ifndef OVERLOAD_STATUS_HPP
#define OVERLOAD_STATUS_HPP
#include "status.hpp"

class Robot;

class OverloadStatus : public Status{
public:
    void apply(Robot& target) const override;
};

#endif
