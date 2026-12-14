#include <random>
#include <typeinfo>
#include "cell_status_set.hpp"



std::size_t CellStatusSet::size() const
{
    return effects_.size();
}

CellStatusSet::~CellStatusSet()
{
    for (Status* effect : effects_)
        delete effect;
}

CellStatusSet::CellStatusSet(const CellStatusSet& other)
{
    CellStatusSet copy;
    for (const Status* effect : other.effects_)
        copy.add(*effect);

    effects_.swap(copy.effects_);
}

CellStatusSet& CellStatusSet::operator=(const CellStatusSet& other)
{
    CellStatusSet copy(other);
    effects_.swap(copy.effects_);
    return *this;
}

bool CellStatusSet::add(const Status& effect)
{
    if (effects_.size() >= kMaxStatusCount)
        return false;

    for (const Status* existing : effects_) {
        if (typeid(*existing) == typeid(effect))
            return false;
    }

    effects_.reserve(effects_.size() + 1);
    effects_.push_back(effect.clone());
    return true;
}

void CellStatusSet::apply_to(Robot& target)
{
    if (effects_.empty())
        return;

    for (const Status* effect : effects_)
        effect->apply(target);

    std::random_device generator;
    std::uniform_int_distribution<std::size_t> choice(0, effects_.size() - 1);
    const auto index = choice(generator);

    delete effects_[index];
    effects_.erase(effects_.begin() + index);
}

std::vector<StatusState> CellStatusSet::get_state() const
{
    std::vector<StatusState> result;
    result.reserve(effects_.size());

    for (const Status* effect: effects_)
        result.push_back(effect->get_state());

    return result;
}
