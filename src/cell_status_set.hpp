#ifndef CELL_STATUS_SET_HPP
#define CELL_STATUS_SET_HPP
#include <vector>
#include <cstddef>
#include "status.hpp"



class CellStatusSet{
    std::vector<Status*> effects_;
    static constexpr int kMaxStatusCount = 2;

   
public:
    CellStatusSet() = default;
    ~CellStatusSet();
    CellStatusSet(const CellStatusSet& other);
    CellStatusSet& operator=(const CellStatusSet& other);

    std::size_t size() const;
    bool add(const Status& effect);
    void apply_to(Robot& target);

    std::vector<StatusState> get_state() const;
};

#endif
