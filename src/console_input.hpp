#ifndef CONSOLE_INPUT_HPP
#define CONSOLE_INPUT_HPP
#include "command.hpp"
#include "position.hpp"

class ConsoleInput{
public:
    Command read_command() const;
    bool read_position(Position& position) const;
};


#endif
