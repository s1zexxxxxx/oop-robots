#ifndef ABILITY_SET_HPP
#define ABILITY_SET_HPP
#include <vector>
#include "ability_type.hpp"
#include "ability.hpp"

class AbilitySet {
    std::vector<Ability*> abilities_;


public:
    AbilitySet() = default;
    ~AbilitySet();
    AbilitySet(const AbilitySet& other);
    AbilitySet& operator=(const AbilitySet& other);


    bool add(const Ability& ability);
    Ability* get(AbilityType type);

    std::vector<AbilityState> get_state() const;
};

#endif
