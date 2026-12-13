#ifndef TELEPORT_ABILITY_HPP
#define TELEPORT_ABILITY_HPP
#include "ability.hpp"


class TeleportAbility : public Ability{
    int energy_cost_;

    static constexpr int kTeleportRadius = 5;
    static constexpr int kEnergyCostReductionPerUpgrade = 2;
    static constexpr int kMinEnergyCost = 1;

public:
    TeleportAbility(int energy_cost);
    int get_energy_cost() const override;
    void upgrade() override;
    bool can_apply(const Robot& user, const GameField& field, const RobotManager& robots, Position target) const override;
    void apply(Robot& user, GameField& field, RobotManager& robots, Position target) override;


};


#endif
