#ifndef RANGEDATTACK_ABILITY_HPP
#define RANGEDATTACK_ABILITY_HPP
#include "ability.hpp"


class RangedAttackAbility : public Ability{
    int energy_cost_;
    int damage_;
    const GameField& field_;
    RobotManager& robots_;

    static constexpr int kAttackRadius = 3;
    static constexpr int kDamageBonusPerUpgrade = 10;

public:
    RangedAttackAbility(int energy_cost, int damage, const GameField& field, RobotManager& robots);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, Position target) const override;
    void apply(Robot& user, Position target) override;
    AbilityType get_type() const override;
    Ability* clone() const override;
    AbilityState get_state() const override;

};


#endif
