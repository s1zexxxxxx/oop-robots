#include "movement_system.hpp"

MovementSystem::MovementSystem(GameField& field, RobotManager& robot_manager)
    : field_(field), robot_manager_(robot_manager)
{ }

bool MovementSystem::try_move(Robot& robot, Direction direction)
{
    int target_x = robot.get_x();
    int target_y = robot.get_y();

    switch(direction){
        case Direction::Up:
            target_y -= 1;
            break;
        case Direction::Down:
            target_y += 1;
            break;
        case Direction::Left:
            target_x -= 1;
            break;
        case Direction::Right:
            target_x += 1;
            break;
    }

    if(!field_.is_inside(target_x, target_y))
        return false;

    const Cell& target_cell = field_.get_cell(target_x, target_y);

    if(!target_cell.is_passable())
        return false;

    Robot* other_robot = robot_manager_.find_robot_at(target_x, target_y);

    if(other_robot != nullptr){
        if(target_cell.get_movement_cost() > robot.get_movement_points())
            return false;
        if(!robot.interact_with(*other_robot))
            return false;
        robot.spend_movement_points(target_cell.get_movement_cost());
        return true;
    }
    if(!robot.get_statuses().can_move())
        return false;
    if(robot.spend_movement_points(target_cell.get_movement_cost())){
        robot.move_to(target_x, target_y);
        field_.on_robot_enter(robot);
        return true;
    }
    return false;

}
