#ifndef POSITION_HPP
#define POSITION_HPP

struct Position {
    int x {0};
    int y {0};

    int distance_to(const Position& other) const;
};



#endif
