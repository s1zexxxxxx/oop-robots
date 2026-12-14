#ifndef STATUS_SET_HPP
#define STATUS_SET_HPP

#include <vector>
#include "status.hpp"
class Robot;

class StatusSet{
    std::vector<Status*> effects_;
    static constexpr int kBurnDamagePerTurn = 5;

    void remove_expired();
public:
    StatusSet() = default;
    ~StatusSet();
    StatusSet(const StatusSet& other);
    StatusSet& operator=(const StatusSet& other);

    void add(const Status& effect);
    bool can_move() const;

    bool allow_ability_use();
    int absorb_damage(int amount);
    void on_turn_end(Robot& robot);

    std::vector<StatusState> get_state() const;
};


#endif
