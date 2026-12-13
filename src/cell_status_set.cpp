#include <random>
#include "cell_status_set.hpp"



CellStatusSet::CellStatusSet() : burning_(KBurningTurns), shield_(kShieldAmount)
{ }


const Status* CellStatusSet::get_effect(StatusType type) const
{
    switch(type){
        case StatusType::Burning:
            return &burning_;
        case StatusType::Overload:
            return &overload_;
        case StatusType::Shield:
            return &shield_;
        case StatusType::Slow:
            return &slow_;
        default:
            return nullptr;
    }
}

std::size_t CellStatusSet::size() const
{
    return types_.size();
}

bool CellStatusSet::add(StatusType type)
{
    if(!get_effect(type))
        return false;
    if(size() >= kMaxStatusCount)
        return false;
    for(StatusType& _type : types_){
        if(_type == type)
            return false;
    }
    types_.push_back(type);
    return true;
}

void CellStatusSet::apply_to(Robot& target)
{
    if(size() == 0)
        return;
    for(StatusType& type : types_){
        const Status* effects = get_effect(type);
        effects->apply(target);
    }

    std::random_device generator;
    std::uniform_int_distribution<int> choice(0,size() - 1);
    int index = choice(generator);
    types_.erase(types_.begin() + index);
}
