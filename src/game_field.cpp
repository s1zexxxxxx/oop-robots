#include <stdexcept>
#include "game_field.hpp"
#include "robot.hpp"


GameField::GameField(int width, int height) : width_(width), height_(height)
{
    if(width > kMaxSize || width < kMinSize)
        throw std::invalid_argument("field width must be between 10 and 30");
    if(height > kMaxSize || height < kMinSize)
        throw std::invalid_argument("field height must be between 10 and 30");

    cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width, Cell(CellType::Normal)));
}

int GameField::get_height() const
{
    return height_;
}

int GameField::get_width() const
{
    return width_;
}

bool GameField::is_inside(int x, int y) const
{
    if(x >= width_ || x < 0 || y >= height_ || y < 0 )
        return false;
    return true;
}

void GameField::check_inside(int x, int y) const
{
    if(!is_inside(x, y))
        throw std::out_of_range("cell coordinates are outside the field");
}

const Cell& GameField::get_cell(int x, int y) const
{
    check_inside(x, y);
    return cells_[y][x];
}

Cell& GameField::get_cell(int x, int y)
{
    check_inside(x, y);
    return cells_[y][x];
}

void GameField::set_cell_type(int x, int y, CellType type) 
{
    check_inside(x, y);
    cells_[y][x] = Cell(type);
}

void GameField::on_robot_enter(Robot& robot)
{
    Cell& cell = get_cell(robot.get_x(), robot.get_y());
    cell.get_statuses().apply_to(robot);
}
