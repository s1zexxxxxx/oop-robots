#ifndef BURNING_STATUS_HPP
#define BURNING_STATUS_HPP
#include "status.hpp"

class Robot;

class BurningStatus : public Status{
    int turns_;
    static constexpr int kBurnDamagePerTurn = 5;
public:
    BurningStatus(int turns);
    void apply(Robot& target) const override;
    Status* clone() const override;
    bool merge_with(const Status&) override; 
    bool is_expired() const override;
    int on_turn_end() override;
    StatusState get_state() const override;
};

#endif
