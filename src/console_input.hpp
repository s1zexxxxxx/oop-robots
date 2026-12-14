#ifndef CONSOLE_INPUT_HPP
#define CONSOLE_INPUT_HPP
#include <map>
#include <string>
#include "command.hpp"
#include "position.hpp"


class ConsoleInput{
    std::map<char, Command> menu_keys_;
    std::map<char, Command> game_keys_;

    Command read_key(const std::map<char, Command>& keys) const;
public:
    ConsoleInput();
    Command read_command() const;
    Command read_menu_command() const;
    bool read_position(Position& position) const;
    bool load_controls(const std::string& filename);
};


#endif
