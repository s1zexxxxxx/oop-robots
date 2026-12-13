#include "game.hpp"
#include <stdexcept>
#include <iostream>

Game::Game() : field_(kFieldWidth, kFieldHeight), ability_system_(field_, robot_manager_), movement_system_(field_, robot_manager_),
                enemy_controller_(movement_system_, robot_manager_, ability_system_, field_), quit_requested_(false)
{
    level_builder_.build(field_, robot_manager_);
}


Direction Game::to_direction(Command command) const
{
    switch(command){
        case Command::MoveUp:
            return Direction::Up;
        case Command::MoveDown:
            return Direction::Down;
        case Command::MoveLeft:
            return Direction::Left;
        case Command::MoveRight:
            return Direction::Right;
        default:
            throw std::logic_error("command is not a movement");
    }
}

bool Game::check_game_over()
{
    if(robot_manager_.get_player()->is_alive() && (robot_manager_.count_enemies() != 0))
        return false;
    renderer_.render(field_, robot_manager_);
    
    if(!robot_manager_.get_player()->is_alive())
        renderer_.render_message("Defeat!");
    else
        renderer_.render_message("Victory!");
    return true;
}

bool Game::resolve_ability_choices()
{
    Robot* robot_player = robot_manager_.get_player();
    while(robot_player->get_pending_ability_choices() > 0){
        renderer_.render_message(
            "Rank up! Choose: 1 - Heal, 2 - Teleport, "
            "3 - Ranged Attack, 4 - Area Attack.\n"
            "A locked ability will be learned; an unlocked ability will be upgraded.\n"
            "q - Quit");
        AbilityType type = AbilityType::Heal;
        Command command = input_.read_command();
        if(command == Command::Quit){
            quit_requested_ = true;
            return false;
        }
        if(!to_ability_type(command, type)){
            renderer_.render_message("Please choose an ability from 1 to 4");
            continue;
        }
        if(!robot_player->apply_ability_choice(type)){
            renderer_.render_message("Unable to apply this choice");
        }
            
    }
    return true;
}

bool Game::to_ability_type(Command command, AbilityType& type) const
{
    switch(command){
        case Command::Heal: {
            type = AbilityType::Heal;
            return true;
        }
        case Command::Teleport: {
            type = AbilityType::Teleport;
            return true;
        }
        case Command::RangedAttack: {
            type = AbilityType::RangedAttack;
            return true;
        }
        case Command::AreaAttack: {
            type = AbilityType::AreaAttack;
            return true;
        }
        default:
            return false;
    }
}

void Game::use_player_ability(AbilityType type)
{
    Robot* robot_player = robot_manager_.get_player();
    Ability* ability = robot_player->get_abilities().get(type);

    if(!ability){
        renderer_.render_message("This ability is locked");
        return;
    }
    Position target {robot_player->get_x(), robot_player->get_y()};
    if(type == AbilityType::Teleport || type == AbilityType::RangedAttack){
        renderer_.render_message("Please input coordinates target: x and y");
        if(!input_.read_position(target)){
            renderer_.render_message("The target coordinates are entered incorrectly");
            return;
        }
    }
    if(!ability_system_.try_use(*robot_player, *ability, target)){
        renderer_.render_message("It's impossible to apply the ability");
        return;
    }
}

void Game::play_player_turn()
{
    Robot* robot_player = robot_manager_.get_player();
    robot_player->reset_movement_points();

    while(true){
        if(!resolve_ability_choices())
            return;
        if(robot_manager_.count_enemies() == 0)
            return;
        renderer_.render(field_, robot_manager_);
        renderer_.render_status(*robot_player);
        renderer_.render_enemies_status(robot_manager_);
        Command command = input_.read_command();

        AbilityType type = AbilityType::Heal;

        if(command == Command::Quit){
            quit_requested_ = true;
            return;
        } 
        else if(command == Command::EndTurn)
            return;
        else if(command == Command::Unknown){
            renderer_.render_message("use w/a/s/d, e - end turn, q - quit, 1 - heal, 2 - teleport, 3 - ranged attack, 4 - area attack");
            continue;
        }
        else if(to_ability_type(command, type))
            use_player_ability(type);
        else{
            if(!movement_system_.try_move(*robot_player, to_direction(command)))
                renderer_.render_message("can't move there");
        }

    }
}

void Game::end_round()
{
    for(Robot& robot : robot_manager_.get_robots()){
        if(robot.is_alive())
            robot.restore_energy(kEnergyRestorePerRound);
    }
    robot_manager_.remove_dead();
}

bool Game::choose_initial_ability()
{
    Robot* robot_player = robot_manager_.get_player();
    renderer_.render_message("Choose initial ability : 1 - Heal, 2 - Teleport, 3 - Ranged Attack, 4 - Area Attack, q - Quit ");

    while(true){
        Command command = input_.read_command();
        if(command == Command::Quit)
            return false;
        AbilityType type = AbilityType::Heal;
        if(!to_ability_type(command, type)){
            renderer_.render_message("Please choose initial ability : 1 - Heal, 2 - Teleport, 3 - Ranged Attack, 4 - Area Attack, q - Quit ");
            continue;
        }

        if(!robot_player->get_abilities().unlock(type))
            return false;
        return true;
    }
}


void Game::run()
{
    if(!choose_initial_ability())
        return;

    while(true){
        play_player_turn();
        
        if(quit_requested_){
            renderer_.render_message("Bye :)");
            return;
        }

        Robot* robot_player = robot_manager_.get_player();
        robot_player->get_statuses().on_turn_end(*robot_player);

        if(check_game_over())
            return;

        enemy_controller_.make_turn();

        if(check_game_over())
            return;

        end_round();
    }
}


