#ifndef OVERLOAD_STATUS_HPP
#define OVERLOAD_STATUS_HPP
#include "status.hpp"

class Robot;

class OverloadStatus : public Status{
    bool active_ = true;
public:
    void apply(Robot& target) const override;
    Status* clone() const override;
    bool merge_with(const Status&) override; 
    bool allow_ability_use() override;
    bool is_expired() const override;
    StatusState get_state() const override;
};

#endif
