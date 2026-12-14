#ifndef SLOW_STATUS_HPP
#define SLOW_STATUS_HPP
#include "status.hpp"

class Robot;

class SlowStatus : public Status{
    int turns_ = 1;
public:
    explicit SlowStatus(int turns = 1);
    
    void apply(Robot& target) const override;
    Status* clone() const override;
    bool merge_with(const Status&) override; 
    bool can_move() const override;
    bool is_expired() const override;
    int on_turn_end() override;
    StatusState get_state() const override;
};

#endif
