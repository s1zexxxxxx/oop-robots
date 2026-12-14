#include <cstddef>
#include "robot_manager.hpp"


std::size_t RobotManager::find_robot_index_at(int x, int y) const
{
    for(std::size_t index = 0; index < robots_.size(); index++) {
        if(robots_[index].is_alive() && robots_[index].get_x() == x && robots_[index].get_y() == y)
            return index;
    }
    return robots_.size();
}

void RobotManager::add_robot(const Robot& robot)
{
    robots_.push_back(robot);
}

Robot* RobotManager::find_robot_at(int x, int y)
{
    std::size_t index = find_robot_index_at(x, y);
    if(index == robots_.size())
        return nullptr;
    return &robots_[index];
}

const Robot* RobotManager::find_robot_at(int x, int y) const
{
    std::size_t index = find_robot_index_at(x, y);
    if(index == robots_.size())
        return nullptr;
    return &robots_[index];
}


Robot* RobotManager::get_player()
{
    for(Robot& robot : robots_) {
        if(robot.get_team() == Team::Player)
            return &robot;
    }
    return nullptr;
}

const Robot* RobotManager::get_player() const
{
    for(const Robot& robot: robots_){
        if(robot.get_team() == Team::Player)
            return &robot;
    }
    return nullptr;
}

int RobotManager::count_enemies() const
{
    int count = 0;
    for(const Robot& robot : robots_) {
        if(robot.is_alive() && robot.get_team() == Team::Enemy)
            count += 1;
    }
    return count;
}

void RobotManager::remove_dead()
{
    for(size_t i = 0; i < robots_.size(); ) {
        if(!robots_[i].is_alive())
            robots_.erase(robots_.begin() + i);
        else 
            ++i;
    }
}

const std::vector<Robot>& RobotManager::get_robots() const
{
    return robots_;
}

std::vector<Robot>& RobotManager::get_robots()
{
    return robots_;
}
