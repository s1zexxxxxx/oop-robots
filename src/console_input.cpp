#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <set>
#include "console_input.hpp"


ConsoleInput::ConsoleInput()
    : menu_keys_{
          {'1', Command::StartFixed}, {'2', Command::StartRandom},
          {'3', Command::StartEndless}, {'q', Command::Quit}, {'l', Command::Load}},
      game_keys_{
          {'w', Command::MoveUp}, {'s', Command::MoveDown},
          {'a', Command::MoveLeft}, {'d', Command::MoveRight},
          {'e', Command::EndTurn}, {'q', Command::Quit},
          {'1', Command::Heal}, {'2', Command::Teleport},
          {'3', Command::RangedAttack}, {'4', Command::AreaAttack}, {'v', Command::Save}, {'l', Command::Load}}
{
}

Command ConsoleInput::read_key(const std::map<char, Command>& keys) const
{
    char key;
    if (!(std::cin >> key))
        return Command::Quit;

    auto it = keys.find(key);
    if (it == keys.end())
        return Command::Unknown;

    return it->second;
}

Command ConsoleInput::read_command() const
{
    return read_key(game_keys_);
}

Command ConsoleInput::read_menu_command() const
{
    return read_key(menu_keys_);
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

bool ConsoleInput::load_controls(const std::string& filename)
{
    *this = ConsoleInput{};

    std::ifstream file(filename);
    if (!file)
        return false;

    const std::map<std::string, Command> names{
        {"StartFixed", Command::StartFixed}, {"StartRandom", Command::StartRandom},
        {"StartEndless", Command::StartEndless}, {"Quit", Command::Quit},
        {"MoveUp", Command::MoveUp}, {"MoveDown", Command::MoveDown},
        {"MoveLeft", Command::MoveLeft}, {"MoveRight", Command::MoveRight},
        {"EndTurn", Command::EndTurn}, {"Heal", Command::Heal},
        {"Teleport", Command::Teleport}, {"RangedAttack", Command::RangedAttack},
        {"AreaAttack", Command::AreaAttack}, {"Save", Command::Save}, {"Load", Command::Load}
    };

    std::map<char, Command> menu, game;
    std::set<Command> menu_seen, game_seen;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string context, name, key, extra;

        if (!(row >> context >> name >> key) || key.size() != 1 || row >> extra)
            return false;
        if (context != "menu" && context != "game")
            return false;

        auto command = names.find(name);
        if (command == names.end())
            return false;

        bool is_menu = context == "menu";
        auto& keys = is_menu ? menu : game;
        auto& seen = is_menu ? menu_seen : game_seen;
        const auto& defaults = is_menu ? menu_keys_ : game_keys_;

        bool allowed = false;
        for (const auto& entry : defaults) {
            if (entry.second == command->second) {
                allowed = true;
                break;
            }
        }

        if (!allowed || keys.count(key[0]) || seen.count(command->second))
            return false;

        keys.emplace(key[0], command->second);
        seen.insert(command->second);
    }

    if (!file.eof() || file.bad() ||
        menu.size() != menu_keys_.size() || game.size() != game_keys_.size())
        return false;

    menu_keys_.swap(menu);
    game_keys_.swap(game);
    return true;
}
