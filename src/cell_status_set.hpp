#ifndef CELL_STATUS_SET_HPP
#define CELL_STATUS_SET_HPP
#include <vector>
#include <cstddef>
#include "slow_status.hpp"
#include "overload_status.hpp"
#include "burning_status.hpp"
#include "shield_status.hpp"
#include "status_type.hpp"



class CellStatusSet{
    SlowStatus slow_;
    OverloadStatus overload_;
    BurningStatus burning_;
    ShieldStatus shield_;
    std::vector<StatusType> types_;

    static constexpr int kMaxStatusCount = 2;
    static constexpr int KBurningTurns = 3;
    static constexpr int kShieldAmount = 20;

    const Status* get_effect(StatusType type) const;
public:
    CellStatusSet();
    std::size_t size() const;
    bool add(StatusType type);
    void apply_to(Robot& target);
};

#endif
