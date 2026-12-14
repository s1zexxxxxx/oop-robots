#ifndef ROBOT_MANAGER_HPP
#define ROBOT_MANAGER_HPP
#include <vector>
#include <cstddef>
#include "robot.hpp"

class RobotManager{
    std::vector<Robot> robots_;
    std::size_t find_robot_index_at(int x, int y) const;
public:
    void add_robot(const Robot& robot);

    Robot* find_robot_at(int x, int y);
    const Robot* find_robot_at(int x, int y) const;
    Robot* get_player();
    const Robot* get_player() const;
    int count_enemies() const;
    void remove_dead();
    const std::vector<Robot>& get_robots() const;
    std::vector<Robot>& get_robots();
};



#endif
