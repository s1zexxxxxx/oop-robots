#include "status_set.hpp"
#include "robot.hpp"


StatusSet::StatusSet(const StatusSet& other) 
{
    StatusSet copy;
    for (const Status* effect : other.effects_)
        copy.add(*effect); 
    effects_.swap(copy.effects_);
}

StatusSet& StatusSet::operator=(const StatusSet& other)
{
    StatusSet copy(other);
    effects_.swap(copy.effects_);
    return *this;
}

void StatusSet::add(const Status& effect)
{
    for (Status* existing : effects_) {
        if (existing->merge_with(effect))
            return;
    }
    effects_.reserve(effects_.size() + 1);
    effects_.push_back(effect.clone());
}

StatusSet::~StatusSet()
{
    for (Status* effect : effects_)
        delete effect;
}


void StatusSet::remove_expired()
{
    auto it = effects_.begin();
    while (it != effects_.end()) {
        if ((*it)->is_expired()) {
            delete *it;
            it = effects_.erase(it);
        } else {
            ++it;
        }
    }
}

bool StatusSet::can_move() const
{
    for (const Status* effect : effects_) {
        if (!effect->can_move())
            return false;
    }
    return true;
}

bool StatusSet::allow_ability_use()
{
    bool allowed = true;
    for (Status* effect : effects_) {
        if (!effect->allow_ability_use())
            allowed = false;
    }
    remove_expired();
    return allowed;
}

int StatusSet::absorb_damage(int amount)
{
    if (amount <= 0)
        return 0;

    for (Status* effect : effects_)
        amount = effect->absorb_damage(amount);

    remove_expired();
    return amount;
}

void StatusSet::on_turn_end(Robot& robot)
{
    int damage = 0;
    for (Status* effect : effects_)
        damage += effect->on_turn_end();

    remove_expired();
    if (damage > 0)
        robot.take_damage(damage);
}

std::vector<StatusState> StatusSet::get_state() const
{
    std::vector<StatusState> result;
    result.reserve(effects_.size());

    for (const Status* effect: effects_)
        result.push_back(effect->get_state());

    return result;
}
