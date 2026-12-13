#include <iostream>
#include <string>
#include "console_input.hpp"


Command ConsoleInput::read_command() const
{
    char key;
    if(!(std::cin >> key))
        return Command::Quit;
    
    switch(key){
        case 'w':
            return Command::MoveUp;
        case 's':
            return Command::MoveDown;
        case 'a':
            return Command::MoveLeft;
        case 'd':
            return Command::MoveRight;
        case 'q':
            return Command::Quit;
        case 'e':
            return Command::EndTurn;
        case '1':
            return Command::Heal;
        case '2':
            return Command::Teleport;
        case '3':
            return Command::RangedAttack;
        case '4':
            return Command::AreaAttack;
        default:
            return Command::Unknown;
    }
}

bool ConsoleInput::read_position(Position& position) const
{
    int x, y;
    std::string remainder;
    if(!(std::cin >> x >> y)){
        if(!(std::cin.eof())){
            std::cin.clear();
            std::getline(std::cin, remainder);
        }
        return false;
    }
    position.x = x; position.y = y;
    return true;
}
