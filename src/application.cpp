#include <utility>
#include "game.hpp"
#include "random_level_builder.hpp"
#include "application.hpp"
#include "save_system.hpp"
#include "game_state.hpp"


template<class G> std::optional<GameState> Application::play(G& game, bool new_game)
{
    View view(game.mode_name());
    bool initial = new_game;
    SaveSystem saves;

    while (true) {
        bool reward = game.player().get_pending_ability_choices() > 0;

        if (initial || reward) {
            view.show_message(initial
                ? "Choose initial ability"
                : "Rank up! Choose an ability to learn or upgrade");
        } else if (game.get_robots().count_enemies() > 0) {
            view.show_turn(game.get_field(), game.get_robots(), game.player());
        }

        Command command = (!initial && !reward &&
                           game.get_robots().count_enemies() == 0)
            ? Command::EndTurn
            : input_.read_command();

        if (command == Command::Quit) {
            view.show_message("Bye :)");
            return std::nullopt;
        }

        if (command == Command::Save) {
            view.show_message(!initial && saves.save(game.get_state(), "save.txt")
                ? "Game saved." : "Cannot save now.");
            continue;
        }

        if (command == Command::Load) {
            GameState loaded;
            if (saves.load(loaded, "save.txt"))
                return loaded;

            view.show_message("Cannot load save. Current game continues.");
            continue;
        }

        AbilityType type{};
        bool ability_command = to_ability_type(command, type);

        if (initial || reward) {
            if (!ability_command) {
                view.show_message("Choose Heal, Teleport, Ranged Attack or Area Attack.");
                continue;
            }

            bool accepted = initial ? game.choose_initial(type)
                                    : game.choose_reward(type);
            if (accepted)
                initial = false;
            else
                view.show_message("Unable to apply this choice.");
            continue;
        }

        if (command == Command::EndTurn) {
            TurnResult result = game.finish_player_turn();
            if (result == TurnResult::Victory || result == TurnResult::Defeat) {
                view.show_turn(game.get_field(), game.get_robots(), game.player());
                view.show_message(result == TurnResult::Victory ? "Victory!" : "Defeat!");
                return std::nullopt;
            }
            if (result == TurnResult::NextLevel)
                view.show_message("Next level!");
            continue;
        }

        if (ability_command) {
            if (!game.has_ability(type)) {
                view.show_message("This ability is locked.");
                continue;
            }

            Position target{game.player().get_x(), game.player().get_y()};
            if (type == AbilityType::Teleport || type == AbilityType::RangedAttack) {
                view.show_message("Enter target coordinates: x y");
                if (!input_.read_position(target)) {
                    view.show_message("Invalid coordinates.");
                    continue;
                }
            }

            if (!game.use_ability(type, target))
                view.show_message("It's impossible to apply the ability.");
            continue;
        }

        if (command == Command::MoveUp || command == Command::MoveDown ||
            command == Command::MoveLeft || command == Command::MoveRight) {
            if (!game.move_player(to_direction(command)))
                view.show_message("Can't move there.");
        } else {
            view.show_message("Unknown command.");
        }
    }
}


Direction Application::to_direction(Command command) const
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

bool Application::to_ability_type(Command command, AbilityType& type) const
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

void Application::run()
{
    if (!input_.load_controls("controls.txt"))
        renderer_.render_message("Invalid or missing controls.txt. Using default controls.");

    while (true) {
        renderer_.render_message(
            "1 - Fixed levels, 2 - Random levels, 3 - Endless, q - Quit");

        switch (input_.read_menu_command()) {
            case Command::StartFixed: {
                Game<LevelBuilder> game;
                if (auto loaded = play(game, true))
                    run_loaded(std::move(*loaded));
                break;
            }
            case Command::StartRandom: {
                Game<RandomLevelBuilder<3>> game;
                if (auto loaded = play(game, true))
                    run_loaded(std::move(*loaded));
                break;
            }
            case Command::StartEndless: {
                Game<RandomLevelBuilder<0>> game;
                if (auto loaded = play(game, true))
                    run_loaded(std::move(*loaded));
                break;
            }
            case Command::Load: {
                GameState loaded;
                SaveSystem saver;
                if (saver.load(loaded, "save.txt"))
                    run_loaded(std::move(loaded));
                else
                    renderer_.render_message("Cannot load save.");
                break;
            }
            case Command::Quit:
                return;
            default:
                renderer_.render_message("Please choose 1, 2, 3 or q or l - load");
        }
    }
}

void Application::run_loaded(GameState state)
{
    std::optional<GameState> next = std::move(state);

    while (next) {
        GameState current = std::move(*next);
        next.reset();

        if (current.mode == "fixed") {
            Game<LevelBuilder> game(current);
            next = play(game, false);
        } else if (current.mode == "random") {
            Game<RandomLevelBuilder<3>> game(current);
            next = play(game, false);
        } else {
            Game<RandomLevelBuilder<0>> game(current);
            next = play(game, false);
        }
    }
}
