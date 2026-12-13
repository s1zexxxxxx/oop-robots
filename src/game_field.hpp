#ifndef GAME_FIELD_HPP
#define GAME_FIELD_HPP

#include <vector>
#include "cell.hpp"
class Robot;

class GameField{
    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_;

    static constexpr int kMinSize = 10;
    static constexpr int kMaxSize = 30;

    void check_inside(int x, int y) const;
public:
    GameField(int width, int height);

    int get_width() const;
    int get_height() const;
    bool is_inside(int x, int y) const;
    const Cell& get_cell(int x, int y) const;
    Cell& get_cell(int x, int y);
    void set_cell_type(int x, int y, CellType type);
    void on_robot_enter(Robot& robot);
};





#endif
