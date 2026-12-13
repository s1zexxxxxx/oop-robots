#ifndef STATUS_SET_HPP
#define STATUS_SET_HPP

class Robot;

class StatusSet{
    int slow_turns_ = 0;
    bool overloaded_ = false;
    int burning_turns_ = 0;
    int shield_ = 0;

    static constexpr int kBurnDamagePerTurn = 5;
public:
    void add_slow();
    void add_overload();
    void add_burning(int turns);
    void add_shield(int amount);
    bool can_move() const;

    bool allow_ability_use();
    int absorb_damage(int amount);
    void on_turn_end(Robot& robot);
};


#endif
