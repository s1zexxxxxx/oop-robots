#ifndef RANGEDATTACK_ABILITY_HPP
#define RANGEDATTACK_ABILITY_HPP
#include "ability.hpp"


class RangedAttackAbility : public Ability{
    int energy_cost_;
    int damage_;

    static constexpr int kAttackRadius = 3;
    static constexpr int kDamageBonusPerUpgrade = 10;

public:
    RangedAttackAbility(int energy_cost, int damage);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const override;
    void apply(Robot& user, GameField& field, RobotManager& robots, Position target) override;


};


#endif
