#ifndef TELEPORT_ABILITY_HPP
#define TELEPORT_ABILITY_HPP
#include "ability.hpp"


class TeleportAbility : public Ability{
    int energy_cost_;
    GameField& field_;
    const RobotManager& robots_;

    static constexpr int kTeleportRadius = 5;
    static constexpr int kEnergyCostReductionPerUpgrade = 2;
    static constexpr int kMinEnergyCost = 1;

public:
    TeleportAbility(int energy_cost, GameField& field, const RobotManager& robots);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, Position target) const override;
    void apply(Robot& user, Position target) override;
    AbilityType get_type() const override;
    Ability* clone() const override;
    AbilityState get_state() const override;
};


#endif
