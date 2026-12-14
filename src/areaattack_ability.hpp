#ifndef AREAATTACK_ABILITY_HPP
#define AREAATTACK_ABILITY_HPP
#include "ability.hpp"


class AreaAttackAbility : public Ability{
    int energy_cost_;
    int damage_;
    int radius_;
    RobotManager& robots_;

    static constexpr int kInitialRadius = 1;
    static constexpr int kRadiusBonusPerUpgrade = 1;

    bool is_target(const Robot& user, const Robot& candidate) const;

public:
    AreaAttackAbility(int energy_cost, int damage, RobotManager& robots, int radius = kInitialRadius);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, Position target) const override;
    void apply(Robot& user, Position target) override;
    AbilityType get_type() const override;
    Ability* clone() const override;
    AbilityState get_state() const override;


};


#endif
