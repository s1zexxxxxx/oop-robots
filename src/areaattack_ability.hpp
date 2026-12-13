#ifndef AREAATTACK_ABILITY_HPP
#define AREAATTACK_ABILITY_HPP
#include "ability.hpp"


class AreaAttackAbility : public Ability{
    int energy_cost_;
    int damage_;
    int radius_;

    static constexpr int kInitialRadius = 1;
    static constexpr int kRadiusBonusPerUpgrade = 1;

    bool is_target(const Robot& user, const Robot& candidate) const;

public:
    AreaAttackAbility(int energy_cost, int damage);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const override;
    void apply(Robot& user, GameField& field, RobotManager& robots, Position target) override;


};


#endif
