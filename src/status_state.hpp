#ifndef STATUS_STATE_HPP
#define STATUS_STATE_HPP

#include "status_type.hpp"

struct StatusState {
    StatusType type{};
    int value{};
};


#endif
