#include <cstddef>
#include "ability_set.hpp"


AbilitySet::AbilitySet(const AbilitySet& other) 
{
    AbilitySet copy;
    copy.abilities_.reserve(other.abilities_.size());
    for (const Ability* ability : other.abilities_)
        copy.abilities_.push_back(ability->clone());
    abilities_.swap(copy.abilities_);
}

AbilitySet& AbilitySet::operator=(const AbilitySet& other)
{
    AbilitySet copy(other);
    abilities_.swap(copy.abilities_);
    return *this;
}

AbilitySet::~AbilitySet()
{
    for (Ability* effect : abilities_)
        delete effect;
}

bool AbilitySet::add(const Ability& ability)
{
    if (get(ability.get_type()))
        return false;

    abilities_.reserve(abilities_.size() + 1);
    abilities_.push_back(ability.clone());
    return true;
}

Ability* AbilitySet::get(AbilityType type)
{
    for (Ability* ability : abilities_) {
        if (ability->get_type() == type)
            return ability;
    }
    return nullptr;
}

std::vector<AbilityState> AbilitySet::get_state() const
{
    std::vector<AbilityState> result;
    result.reserve(abilities_.size());

    for (const Ability* ability : abilities_)
        result.push_back(ability->get_state());

    return result;
}
