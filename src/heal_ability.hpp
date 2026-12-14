#ifndef HEAL_ABILITY_HPP
#define HEAL_ABILITY_HPP

#include "ability.hpp"

class HealAbility : public Ability {
    int healing_amount_;
    int energy_cost_;

    static constexpr int kHealingBonusPerUpgrade = 20;
public:
    HealAbility(int healing_amount, int energy_cost);

    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, Position target) const override;
    void apply(Robot& user, Position target) override;
    AbilityType get_type() const override;
    Ability* clone() const override;
    AbilityState get_state() const override;
};


#endif
